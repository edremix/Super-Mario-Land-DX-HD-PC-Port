#include "save_transfer.h"
#include "achievements.h"
#include "gbrt.h"
#include "gb_snapshot.h"
#include "gb_host_paths.h"
#include "platform_sdl.h"
#include "gb_ui_i18n.h"
#include <filesystem>
#include <fstream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <cstring>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <SDL.h>
#include <SDL_syswm.h>
#endif
namespace fs=std::filesystem;
static const size_t limit=64u*1024u*1024u;
static std::string status;
static bool write_atomic(const fs::path& path,const void* bytes,size_t size) {
    fs::path temporary=path; temporary += ".tmp";
    std::ofstream out(temporary,std::ios::binary|std::ios::trunc);
    if(!out) return false;
    out.write(static_cast<const char*>(bytes),size);out.close();
    if(!out) {std::error_code ec;fs::remove(temporary,ec);return false;}
#ifdef _WIN32
    bool ok=MoveFileExW(temporary.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
    std::error_code ec;fs::rename(temporary,path,ec);bool ok=!ec;
#endif
    if(!ok){std::error_code ec;fs::remove(temporary,ec);}return ok;
}
static bool checkpoint(GBContext* ctx,const fs::path& path) {
    uint8_t* data=nullptr;size_t size=0;
    if(!gb_snapshot_serialize(ctx,&data,&size))return false;
    bool ok=write_atomic(path,data,size);free(data);return ok;
}
static bool backup(GBContext* ctx) {
    char folder[1024];gb_host_state_path("Save Backups",folder,sizeof folder);
    std::error_code ec;fs::path dir=fs::u8path(folder);fs::create_directories(dir,ec);if(ec)return false;
    static unsigned counter=0;
    auto now=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    return checkpoint(ctx,dir/(std::string(ctx->save_id)+"-before-import-"+std::to_string(now)+"-"+std::to_string(++counter)+".smlsave"));
}
int sml_save_transfer(GBContext* ctx,int operation,const char* path) {
    if(!ctx||!path||!*path||operation<1||operation>4)return -1;
    try {
        fs::path file=fs::u8path(path);
        if(operation==1)return checkpoint(ctx,file)?1:-2;
        if(operation>=3&&(!ctx->eram||!ctx->eram_size))return -4;
        if(operation==3)return write_atomic(file,ctx->eram,ctx->eram_size)?1:-2;
        std::error_code ec;auto size=fs::file_size(file,ec);
        if(ec||size==0||size>limit)return -1;
        if(operation==4&&size!=ctx->eram_size) {
#ifdef FEATURE_GAME2
            return -1;
#else
            // Some GB cores store 2 KiB cartridges in an 8/32 KiB SRAM
            // container. Accept only recognizable padding or RAM mirrors.
            if(ctx->eram_size!=2048||(size!=8192&&size!=32768))return -1;
#endif
        }
        std::vector<uint8_t> data(static_cast<size_t>(size));std::ifstream in(file,std::ios::binary);
        if(!in.read(reinterpret_cast<char*>(data.data()),data.size()))return -2;
#ifndef FEATURE_GAME2
        if(operation==4) {
            bool empty=true;for(uint8_t value:data)if(value!=255){empty=false;break;}
            if(empty)return -6; // An erased SRAM image contains no recoverable progress.
        }
        if(operation==4&&data.size()!=ctx->eram_size) {
            bool zero=true,ff=true,mirror=true;
            for(size_t i=ctx->eram_size;i<data.size();++i) {
                zero=zero&&data[i]==0;ff=ff&&data[i]==255;
                mirror=mirror&&data[i]==data[i%ctx->eram_size];
            }
            if(!zero&&!ff&&!mirror)return -1;
            data.resize(ctx->eram_size);
        }
#endif
        if(!backup(ctx))return -3; // Never replace live progress without a recoverable checkpoint.
        if(operation==2)return gb_platform_load_state_data(ctx,data.data(),data.size())?1:-1;
        char battery[1024];if(!gb_platform_battery_path(ctx,battery,sizeof battery))return -2;
        if(!write_atomic(fs::u8path(battery),data.data(),data.size()))return -2;
        sml_ach_host_event(ctx,"battery_import");
        memcpy(ctx->eram,data.data(),data.size());ctx->eram_dirty=0;ctx->eram_dirty_frame=0;
        gb_rewind_clear(ctx);gb_platform_request_restart();return 1;
    }catch(...){return -2;}
}
#ifdef _WIN32
static void choose_file(GBContext* ctx,int operation) {
    SDL_SysWMinfo wm;SDL_VERSION(&wm.version);HWND owner=nullptr;
    if(SDL_Window* window=SDL_GetKeyboardFocus())if(SDL_GetWindowWMInfo(window,&wm))owner=wm.info.win.window;
    bool importing=operation==2||operation==4;
    if(importing&&MessageBoxW(owner,gb_ui_language()?L"Der Import ersetzt den aktuellen Stand. Vorher wird automatisch eine Sicherung erstellt. Fortfahren?":L"Import replaces current progress. An automatic backup is created first. Continue?",gb_ui_language()?L"Spielstand importieren":L"Import save",MB_YESNO|MB_ICONQUESTION)!=IDYES)return;
    wchar_t file[32768]={};
    if(!importing)swprintf(file,32768,L"%ls.%ls",fs::u8path(ctx->save_id).wstring().c_str(),operation==3?L"sav":L"smlsave");
    OPENFILENAMEW dialog={};dialog.lStructSize=sizeof dialog;dialog.hwndOwner=owner;dialog.lpstrFile=file;dialog.nMaxFile=32768;
    dialog.lpstrFilter=operation>=3?L"Battery save (*.sav;*.srm)\0*.sav;*.srm\0\0":L"Game checkpoint (*.smlsave;*.state*)\0*.smlsave;*.state*\0\0";
    dialog.lpstrDefExt=operation>=3?L"sav":L"smlsave";
    dialog.Flags=OFN_EXPLORER|OFN_NOCHANGEDIR|OFN_PATHMUSTEXIST|(importing?OFN_FILEMUSTEXIST:OFN_OVERWRITEPROMPT);
    if(!(importing?GetOpenFileNameW(&dialog):GetSaveFileNameW(&dialog)))return;
    int result=sml_save_transfer(ctx,operation,fs::path(file).u8string().c_str());
    status=result==1?(operation==4?"Imported. Restarting game.":"Save transfer completed."):
        result==-6?"This .sav/.srm file is empty. No saved progress was found. Current progress is unchanged.":result==-3?"Backup failed. Nothing was imported.":result==-1?"Incompatible or damaged save. Current progress is unchanged.":"Cannot read or write this file.";
}
#endif
void sml_draw_save_menu(GBContext* ctx) {
    if(Ui::Button("Save games"))Ui::OpenPopup("Save games");
    if(Ui::BeginPopup("Save games")) {
        Ui::TextWrapped("Checkpoints resume this exact moment. Use the same game, platform and compatible build.");
#ifdef _WIN32
        if(Ui::Button("Export checkpoint"))choose_file(ctx,1);
        Ui::SameLine();if(Ui::Button("Import checkpoint"))choose_file(ctx,2);
        if(ctx&&ctx->eram_size) {
            Ui::Separator();Ui::TextWrapped("Battery saves (.sav) transfer normal game progress. Import restarts the game.");
            if(Ui::Button("Export .sav"))choose_file(ctx,3);
            Ui::SameLine();if(Ui::Button("Import .sav / .srm"))choose_file(ctx,4);
        }
#endif
        Ui::TextWrapped("Before import, a checkpoint is saved in User Data / Save Backups.");
        if(!status.empty())Ui::TextWrapped(status.c_str());
        Ui::EndPopup();
    }
}
