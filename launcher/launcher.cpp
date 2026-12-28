#ifndef UNICODE
#define UNICODE
#endif
#define _UNICODE
#include <windows.h>
#include <shlobj.h>
#include <commdlg.h>
#include <bcrypt.h>
#include <string>
#include <vector>
#include "game_config.h"

static bool exists(const std::wstring& p) {return GetFileAttributesW(p.c_str())!=INVALID_FILE_ATTRIBUTES;}
static bool quiet=false;
static bool german=false;
static bool managed=false;
static void output(const std::string& line) {
    DWORD written=0; HANDLE out=GetStdHandle(STD_OUTPUT_HANDLE);
    if(out && out!=INVALID_HANDLE_VALUE)WriteFile(out,line.data(),(DWORD)line.size(),&written,nullptr);
}
static std::wstring environment(const wchar_t* name) {
    wchar_t value[32768];DWORD n=GetEnvironmentVariableW(name,value,32768);
    return n>0 && n<32768 ? std::wstring(value,n) : std::wstring();
}
static std::wstring absolute(const std::wstring& path) {
    wchar_t full[32768];DWORD n=GetFullPathNameW(path.c_str(),32768,full,nullptr);
    return n>0 && n<32768 ? std::wstring(full,n) : std::wstring();
}
static void error(const std::wstring& original) {if(managed){
 int n=WideCharToMultiByte(CP_UTF8,0,original.c_str(),-1,nullptr,0,nullptr,nullptr);
 std::string text(n,0);WideCharToMultiByte(CP_UTF8,0,original.c_str(),-1,&text[0],n,nullptr,nullptr);
 if(!text.empty())text.pop_back();output(text+"\n");return;
 }if(quiet)return;std::wstring s=original;
 if(german){const wchar_t* pairs[][2]={
 {L"The user-data folder could not be found.",L"Der Benutzerdatenordner wurde nicht gefunden."},
 {L"The user-data folder could not be created:",L"Der Benutzerdatenordner konnte nicht erstellt werden:"},
 {L"The required DX ROM is missing or does not match this port.",L"Die erforderliche DX-ROM fehlt oder passt nicht zu diesem Port."},
 {L"The selected file is not the supported DX ROM. Select the exact version listed in ROM-CHECKSUMS.md.",L"Die ausgewählte Datei ist nicht die unterstützte DX-ROM. Wähle die exakte Version aus ROM-CHECKSUMS.md."},
 {L"The ROM could not be imported into the user-data folder.",L"Die ROM konnte nicht in den Benutzerdatenordner importiert werden."},
 {L"Run the installer again and select the exact ROM listed in Installation.html.",L"Starte die Installation erneut und waehle die in Installation.html genannte ROM."},
 {L"Expected SHA-256:",L"Erwarteter SHA-256:"},
 {L"The game executable is missing. Reinstall the application.",L"Die Spieldatei fehlt. Installiere die Anwendung erneut."},
 {L"A runtime dependency is missing:",L"Eine Laufzeitbibliothek fehlt:"},
 {L"Reinstall the application.",L"Installiere die Anwendung erneut."},
 {L"The game could not be started. Check your installation and security software.",L"Das Spiel konnte nicht gestartet werden. Pruefe Installation und Sicherheitssoftware."},
 {L"The game stopped with an error. Details are saved in:",L"Das Spiel wurde mit einem Fehler beendet. Details stehen hier:"}};
 for(auto& pair:pairs){size_t at=s.find(pair[0]);if(at!=std::wstring::npos)s.replace(at,wcslen(pair[0]),pair[1]);}}
 MessageBoxW(nullptr,s.c_str(),APP_TITLE,MB_OK|MB_ICONERROR);}

static std::string sha256(const std::wstring& path) {
    HANDLE file=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
    if(file==INVALID_HANDLE_VALUE)return {};
    BCRYPT_ALG_HANDLE provider=nullptr;BCRYPT_HASH_HANDLE hash=nullptr;
    unsigned char digest[32],buffer[65536];DWORD count=0;bool ok=false;
    if(BCryptOpenAlgorithmProvider(&provider,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0 &&
       BCryptCreateHash(provider,&hash,nullptr,0,nullptr,0,0)>=0) {
        ok=true;
        for(;;){if(!ReadFile(file,buffer,sizeof buffer,&count,nullptr)){ok=false;break;}if(!count)break;if(BCryptHashData(hash,buffer,count,0)<0){ok=false;break;}}
        if(ok && BCryptFinishHash(hash,digest,sizeof digest,0)<0)ok=false;
    }
    CloseHandle(file);if(hash)BCryptDestroyHash(hash);if(provider)BCryptCloseAlgorithmProvider(provider,0);
    if(!ok)return {};
    const char* hex="0123456789abcdef";std::string result;for(unsigned char c:digest){result+=hex[c>>4];result+=hex[c&15];}return result;
}
static bool directory(const std::wstring& p){int result=SHCreateDirectoryExW(nullptr,p.c_str(),nullptr);return result==ERROR_SUCCESS||result==ERROR_ALREADY_EXISTS||result==ERROR_FILE_EXISTS;}
int WINAPI wWinMain(HINSTANCE,HINSTANCE,LPWSTR,int) {
    wchar_t module[32768];GetModuleFileNameW(nullptr,module,32768);
    std::wstring app=module;app.resize(app.find_last_of(L"\\/"));
    int argc=0;LPWSTR* argv=CommandLineToArgvW(GetCommandLineW(),&argc);
    bool check=false,open_data=false,prepare=false;std::wstring aspect,game,data_option;
    for(int i=1;i<argc;i++) {std::wstring arg=argv[i];if(arg==L"--check")check=true;else if(arg==L"--open-data")open_data=true;else if(arg==L"--original")aspect=L"original";else if(arg==L"--4-3")aspect=L"4:3";else if(arg==L"--16-9")aspect=L"16:9";
      else if(arg==L"--prepare")prepare=true;
      else if(arg.rfind(L"--game=",0)==0)game=absolute(arg.substr(7));
      else if(arg==L"--game" && i+1<argc)game=absolute(argv[++i]);
      else if(arg.rfind(L"--data-dir=",0)==0)data_option=absolute(arg.substr(11));
      else if(arg==L"--data-dir" && i+1<argc)data_option=absolute(argv[++i]);}
    LocalFree(argv); quiet=check;
    managed=prepare || environment(L"RECOMPLAUNCHER")==L"1";
    std::wstring data=environment(L"RECOMPLAUNCHER_DATA");
    bool portable=!data.empty() || !data_option.empty();
    if(data.empty())data=data_option;
    if(managed && data.empty()){output("Pass --data-dir or set RECOMPLAUNCHER_DATA to a writable data folder.\n");return 2;}
    if(data.empty())data=environment(L"SML_DATA_DIR");
    if(data.empty()){wchar_t base[MAX_PATH];if(FAILED(SHGetFolderPathW(nullptr,CSIDL_LOCAL_APPDATA|CSIDL_FLAG_CREATE,nullptr,SHGFP_TYPE_CURRENT,base))){error(L"The user-data folder could not be found.");return 2;}data=std::wstring(base)+L"\\edremix\\"+GAME_ID;}
    data=absolute(data);
    {HANDLE f=CreateFileW((data+L"\\ui_language.ini").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);if(f!=INVALID_HANDLE_VALUE){char text[128]={};DWORD n=0;if(ReadFile(f,text,127,&n,nullptr))german=std::string(text,n).find("language=de")!=std::string::npos;CloseHandle(f);}}
    if(!directory(data)||!directory(data+L"\\cheats\\"+GAME_ID)||!directory(data+L"\\borders")){error(L"The user-data folder could not be created:\n"+data);return 3;}
    CopyFileW((app+L"\\borders\\gameboy-color-frame.png").c_str(),(data+L"\\borders\\gameboy-color-frame.png").c_str(),TRUE);
    for(const wchar_t* file:{L"runtime_prefs.ini",L"keybinds.ini"})CopyFileW((app+L"\\defaults\\"+file).c_str(),(data+L"\\"+file).c_str(),TRUE);
    CopyFileW((app+L"\\defaults\\spiel.cht").c_str(),(data+L"\\cheats\\"+GAME_ID+L"\\spiel.cht").c_str(),TRUE);
    if(open_data){ShellExecuteW(nullptr,L"open",data.c_str(),nullptr,nullptr,SW_SHOWNORMAL);return 0;}
    std::wstring kept=data+L"\\content\\game.gbc";
    if(prepare) {
        // No lock files. A cancelled copy is discarded on the next run.
        std::wstring pending=kept+L".pending";DeleteFileW(pending.c_str());
        output("progress 0.1 Checking your DX ROM\n");
        if(!game.empty() && sha256(game)!=ROM_SHA256){
            output("wrong-input game This ROM does not match this port. Choose the exact DX version listed in ROM-CHECKSUMS.md.\n");return 4;
        }
        if(sha256(kept)==ROM_SHA256){output("progress 1 Already built\n");return 0;}
        if(game.empty()){output("wrong-input game Choose your matching DX ROM to finish setup.\n");return 4;}
        output("progress 0.5 Importing your ROM\n");
        if(!directory(data+L"\\content") || !CopyFileW(game.c_str(),pending.c_str(),FALSE) ||
           sha256(pending)!=ROM_SHA256 || !MoveFileExW(pending.c_str(),kept.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
            DeleteFileW(pending.c_str());output("Cannot save the ROM. Check free space and write access to the data folder.\n");return 3;
        }
        output("progress 1 ROM ready\n");return 0;
    }
    std::wstring rom=game.empty() ? (portable ? kept : app+L"\\game.gbc") : game;
    if(!prepare && game.empty() && sha256(rom)!=ROM_SHA256) {
        wchar_t selected[32768]={};
        OPENFILENAMEW dialog={sizeof(dialog)};
        dialog.hwndOwner=nullptr;
        dialog.lpstrFilter=L"Game Boy Color ROM (*.gbc;*.gb;*.rom)\0*.gbc;*.gb;*.rom\0All files (*.*)\0*.*\0\0";
        dialog.lpstrFile=selected;
        dialog.nMaxFile=(DWORD)(sizeof(selected)/sizeof(selected[0]));
        dialog.lpstrTitle=L"Select your matching DX ROM";
        dialog.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_HIDEREADONLY;
        if(!GetOpenFileNameW(&dialog)) {
            if(CommDlgExtendedError()) error(L"The ROM selection dialog could not be opened.");
            return 0;
        }
        std::wstring selected_rom=absolute(selected);
        if(sha256(selected_rom)!=ROM_SHA256) {
            error(L"The selected file is not the supported DX ROM. Select the exact version listed in ROM-CHECKSUMS.md.");
            return 4;
        }
        if(_wcsicmp(selected_rom.c_str(),absolute(kept).c_str())!=0 &&
           (!directory(data+L"\\content") || !CopyFileW(selected_rom.c_str(),kept.c_str(),FALSE))) {
            error(L"The ROM could not be imported into the user-data folder.");
            return 3;
        }
        rom=kept;
    }
    if(sha256(rom)!=ROM_SHA256){error(L"The required DX ROM is missing or does not match this port.\n\nFor the portable package, copy your matching ROM beside Launch.exe as game.gbc, or pass --game=<path>. In RecompLauncher, run Set Up again.\n\nExpected SHA-256:\n"+std::wstring(ROM_SHA256_W));return 4;}
    if(!exists(app+L"\\"+GAME_ID+L".exe")){error(L"The game executable is missing. Reinstall the application.");return 5;}
    for(const wchar_t* dll:{L"SDL2.dll",L"libc++.dll",L"libunwind.dll",L"libwinpthread-1.dll",L"libEGL.dll",L"libGLESv2.dll",L"zlib1.dll",L"libgcc_s_seh-1.dll",L"libstdc++-6.dll"})if(!exists(app+L"\\"+dll)){error(std::wstring(L"A runtime dependency is missing: ")+dll+L"\nReinstall the application.");return 6;}
    if(check)return 0;
    SetEnvironmentVariableW(L"GBRECOMP_ROM_PATH",rom.c_str());
    SetEnvironmentVariableW(L"GBRECOMP_STATE_DIR",data.c_str());SetEnvironmentVariableW(L"GBRECOMP_ASSET_DIR",app.c_str());
    SetEnvironmentVariableW(L"GBRECOMP_NO_LAUNCHER",L"1");SetEnvironmentVariableW(L"GBRECOMP_STRICT_STATIC",L"1");
    if(!aspect.empty())SetEnvironmentVariableW(L"SML_ASPECT",aspect.c_str());
    SECURITY_ATTRIBUTES sa={sizeof(sa),nullptr,TRUE};
    HANDLE log=CreateFileW((data+L"\\Game.log").c_str(),GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    HANDLE input=CreateFileW(L"NUL",GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,OPEN_EXISTING,0,nullptr);
    STARTUPINFOW start={sizeof(start)};start.dwFlags=STARTF_USESHOWWINDOW;start.wShowWindow=SW_SHOW;
    if(log!=INVALID_HANDLE_VALUE&&input!=INVALID_HANDLE_VALUE){start.dwFlags|=STARTF_USESTDHANDLES;start.hStdOutput=log;start.hStdError=log;start.hStdInput=input;}
    std::wstring line=L"\""+app+L"\\"+GAME_ID+L".exe\"";std::vector<wchar_t> cmd(line.begin(),line.end());cmd.push_back(0);
    PROCESS_INFORMATION process={};BOOL launched=CreateProcessW(nullptr,cmd.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,(portable ? data : app).c_str(),&start,&process);
    if(log!=INVALID_HANDLE_VALUE)CloseHandle(log);if(input!=INVALID_HANDLE_VALUE)CloseHandle(input);
    if(!launched){error(L"The game could not be started. Check your installation and security software.");return 7;}
    WaitForSingleObject(process.hProcess,INFINITE);DWORD code=0;GetExitCodeProcess(process.hProcess,&code);CloseHandle(process.hProcess);CloseHandle(process.hThread);
    if(code)error(L"The game stopped with an error. Details are saved in:\n"+data+L"\\Game.log");
    return (int)code;
}


