#include "achievements.h"
#include "gbrt.h"
#include "gb_host_paths.h"
#include "gb_snapshot.h"
#include "cheats.h"
#include "rl_achievements.h"
#include "rl_retroachievements.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <vector>
#ifndef SML_ACH_NO_UI
#include "gb_ui_i18n.h"
#include "imgui.h"
#endif
extern "C" int gb_platform_features_speed_get(void);
#ifdef __ANDROID__
extern void sml_ach_android_http(void);
extern void sml_ach_android_poll(void);
extern void sml_ach_android_notice(const char*);
#endif
namespace {
GBContext* machine;
bool initialized=false, enabled=false, tainted=false, primed=false, active_before=false;
unsigned collected=0, emitted=0;
int last_coins=0;
int last_mode=-1;
uint64_t last_frame=~uint64_t(0);
std::string status_text="RetroAchievements: disabled", toast;
std::chrono::steady_clock::time_point toast_until, idle_at;
std::filesystem::path account_dir;
#ifdef FEATURE_GAME2
constexpr const char* product="SuperMarioLand2DX-edremix";
constexpr const char* sha="1dd604a91b9ee99ef381cc795da3ae28c72d04ba9de78b355df829e56ce49c46";
constexpr const char* md5="946a4a60bbd5328ca2250d5f9f0606c7";
#else
constexpr const char* product="SuperMarioLandDX-edremix";
constexpr const char* sha="cc71de49e45c331c4a2aeb70ccc5bcb4dfb182b7ba4ec584290bf045ab8bf258";
constexpr const char* md5="b45f850d25943a636d9999f90a2bbaa8";
#endif
void wipe(char* text,size_t size){volatile char* p=text;while(size--)*p++=0;}
bool identity(GBContext* ctx){
    if(!ctx||!ctx->rom||!ctx->rom_size)return false;
    char hex[65];for(int i=0;i<32;++i)snprintf(hex+i*2,3,"%02x",ctx->rom_sha256[i]);
    return !strcmp(hex,sha);
}
int byte(uint32_t a){uint8_t v=0;return sml_ach_read(a,&v,1,machine)==1?v:-1;}
int bcd(int n){return n>=0 && (n&15)<10 && (n>>4)<10 ? (n>>4)*10+(n&15) : -1;}
bool playing(){
#ifdef FEATURE_GAME2
    return byte(0xff9b)==4 && byte(0xa2ce)==0;
#else
    int level=byte(0xffb4);return byte(0xffb3)==0 && byte(0xff9f)==0 && level>=0x11 && level<=0x43 && (level&15)>=1 && (level&15)<=3;
#endif
}
int coins(){
#ifdef FEATURE_GAME2
    int low=bcd(byte(0xa262)),high=byte(0xa263);return low>=0 && high>=0 && high<=9 ? high*100+low : -1;
#else
    return bcd(byte(0xfffa));
#endif
}
void notice(const rl_ra_notice_t* n,void*){
    status_text=std::string("RetroAchievements: ")+n->title+" — "+n->text;
    toast=status_text;toast_until=std::chrono::steady_clock::now()+std::chrono::seconds(7);
#ifdef __ANDROID__
    sml_ach_android_notice(status_text.c_str());
#endif
    // Account tokens and credentials are deliberately never logged.
}
void settings(){
    std::error_code ec;std::filesystem::create_directories(account_dir,ec);
    if(ec){status_text="Cannot create the RetroAchievements account folder.";return;}
    std::ofstream out(account_dir/"enabled.ini");out<<"enabled="<<(enabled?1:0)<<"\n";
}
void activate(){
    if(!initialized||!enabled)return;
    rl_ra_set_data_dir(account_dir.u8string().c_str());
    rl_ra_on_notice(notice,nullptr);
    if(!rl_ra_enable(product,"2.4.0")){status_text="RetroAchievements is unavailable in this build.";return;}
    rl_ra_load_game_hash(md5); // Only after the exact immutable project SHA-256 matched.
    rl_ra_hold(tainted?1:0);
    status_text="RetroAchievements: sign in to use the original set (Casual only).";
}
size_t host_size(GBContext*){return initialized?24+rl_ra_state_size():0;}
bool host_save(GBContext*,void* target,size_t size){
    size_t n=rl_ra_state_size();if(size!=24+n)return false;
    uint8_t* out=static_cast<uint8_t*>(target);memcpy(out,"SMLACH1\n",8);
    auto put=[&](size_t at,uint32_t value){for(int i=0;i<4;i++)out[at+i]=uint8_t(value>>(i*8));};
    put(8,collected);put(12,emitted);put(16,uint32_t(n));put(20,tainted?1:0);
    return !n||rl_ra_state_save(out+24,n)!=0;
}
void host_restore(GBContext*,const void* source,size_t size){
    if(!initialized)return;
    const uint8_t* in=static_cast<const uint8_t*>(source);
    auto get=[&](size_t at){uint32_t v=0;for(int i=0;i<4;i++)v|=uint32_t(in[at+i])<<(i*8);return v;};
    bool valid=in && size>=24 && !memcmp(in,"SMLACH1\n",8) && get(16)==size-24;
    collected=valid?std::min(get(8),100000u):0;
    // Never roll back already reported events or clear a tainted live session.
    if(valid){emitted|=get(12);tainted=tainted||get(20)!=0;}
    if(!valid || !rl_ra_state_load(size>24 && valid?in+24:nullptr,valid?size-24:0))rl_ra_state_load(nullptr,0);
    rl_ra_hold(tainted?1:0);rl_ach_save_loaded();rl_ach_casual("state_restore");
    primed=false;active_before=false;last_mode=-1;last_frame=~uint64_t(0);
}
const GBSnapshotAuxiliary auxiliary={"sml-achievements",1,host_size,host_save,host_restore};
void ensure(GBContext* ctx){
    if(initialized||!identity(ctx))return;
    machine=ctx;account_dir=std::filesystem::u8path(gb_host_state_dir())/"accounts"/"retroachievements";
    rl_ach_set_info("","2.4.0"); // The launcher owns the catalog identity; do not invent one.
    rl_ach_init("gb",sml_ach_read,ctx);initialized=true;
#ifdef __ANDROID__
    sml_ach_android_http();
#endif
    gb_snapshot_set_auxiliary(&auxiliary);
    std::ifstream in(account_dir/"enabled.ini");std::string line;std::getline(in,line);enabled=line=="enabled=1";
    if(enabled)activate();
    if(tainted)rl_ach_casual("cheats");
}
void emit(unsigned mask,const char* event){if(!(emitted&mask)){emitted|=mask;rl_ach_event(event);}}
}

uint32_t sml_ach_read(uint32_t address,uint8_t* buffer,uint32_t count,void* user){
    auto ctx=static_cast<GBContext*>(user);if(!ctx||!buffer||!count||address>0x33fff)return 0;
    uint32_t read=0;
    for(;read<count && address<=0x33fff;++read,++address){
        uint32_t a=address;if(a>=0xe000 && a<0xfe00)a-=0x2000;
        const uint8_t* p=nullptr;
        if(a<0x8000){size_t off=a<0x4000?a:size_t(ctx->rom_bank)*0x4000+(a-0x4000);if(ctx->rom&&off<ctx->rom_size)p=ctx->rom+off;}
        else if(a<0xa000){if(ctx->vram)p=ctx->vram+(a-0x8000);}
        else if(a<0xc000){size_t off=a-0xa000;if(ctx->eram&&off<ctx->eram_size)p=ctx->eram+off;}
        else if(a<0xe000){if(ctx->wram)p=ctx->wram+(a-0xc000);} // physical banks 0/1, independent of SVBK
        else if(a>=0xfe00&&a<0xfea0){if(ctx->oam)p=ctx->oam+(a-0xfe00);}
        else if(a>=0xff00&&a<0xff80){if(ctx->io)p=ctx->io+(a-0xff00);}
        else if(a>=0xff80&&a<0xffff){if(ctx->hram)p=ctx->hram+(a-0xff80);}
        else if(a==0xffff){if(ctx->io)p=ctx->io+0x80;}
        else if(a>=0x10000&&a<0x16000){if(ctx->wram)p=ctx->wram+0x2000+(a-0x10000);}
        else if(a>=0x16000){size_t off=0x2000+(a-0x16000);if(ctx->eram&&off<ctx->eram_size)p=ctx->eram+off;}
        if(!p)break;buffer[read]=*p;
    }
    return read;
}
void sml_ach_prepare(GBContext* ctx){machine=ctx;primed=false;active_before=false;last_mode=-1;collected=emitted=0;last_frame=~uint64_t(0);}
void sml_ach_frame(GBContext* ctx){
    ensure(ctx);if(!initialized||machine!=ctx)return;
    if(last_frame==ctx->completed_frames)return;last_frame=ctx->completed_frames;
    for(int i=0;i<gb_cheats_count();i++)if(gb_cheats_get(i)->enabled)sml_ach_host_event(ctx,"cheats");
    if(gb_platform_features_speed_get()!=100)sml_ach_host_event(ctx,"speedhack");
    const bool active=playing();const int value=coins();
    if(!tainted && primed && active && active_before && value>=0 && last_coins>=0){
        int delta=value-last_coins;
#ifndef FEATURE_GAME2
        if(delta<0 && last_coins>=90 && value<=10)delta+=100;
#endif
        if(delta>0 && delta<=10){collected+=unsigned(delta);emit(1,"coin_found");if(collected>=10)emit(2,"ten_live_coins");if(collected>=25)emit(4,"twentyfive_live_coins");}
    }
    #ifdef FEATURE_GAME2
    int mode=byte(0xff9b);
    bool ending=mode==0x12 && last_mode!=mode && byte(0xa2d5)!=0 && byte(0xa2ce)==0;
    #else
    int mode=byte(0xffb3);
    bool ending=last_mode==0x2d && mode==0x2e && byte(0xffb4)==0x43 && byte(0xff9f)==0;
    #endif
    if(!tainted && primed && last_mode>=0 && ending)emit(8,"ending_reached");
    last_coins=value;last_mode=mode;primed=true;active_before=active;
    rl_ra_hold(tainted?1:0);rl_ach_frame();
}
void sml_ach_poll(){
    ensure(machine);
#ifdef __ANDROID__
    sml_ach_android_poll();
#endif
    if(!initialized)return;
    auto now=std::chrono::steady_clock::now();if(now>=idle_at){rl_ra_idle();idle_at=now+std::chrono::milliseconds(250);}
}
void sml_ach_host_event(GBContext* ctx,const char* event){
    if(!event)return;
    if(!strcmp(event,"shutdown")){if(initialized)rl_ach_shutdown();initialized=false;machine=nullptr;gb_snapshot_set_auxiliary(nullptr);return;}
    if(!strcmp(event,"idle")){sml_ach_poll();return;}
    if(!strcmp(event,"cheats")||!strcmp(event,"debug")){bool first=!tainted;tainted=true;primed=false;if(initialized){rl_ra_hold(1);if(first)rl_ach_casual(event);}return;}
    if(!strcmp(event,"reset")){if(initialized){rl_ra_reset();primed=false;active_before=false;last_mode=-1;last_frame=~uint64_t(0);}return;}
    if(!initialized)return;
    if(!strcmp(event,"battery_load")||!strcmp(event,"battery_import")){rl_ach_save_loaded();rl_ra_state_load(nullptr,0);primed=false;active_before=false;last_mode=-1;if(!strcmp(event,"battery_import"))rl_ach_casual("save_import");}
    else if(!strcmp(event,"speedhack")) {static bool reported=false;if(!reported){rl_ach_casual("speedhack");reported=true;}}
    (void)ctx;
}
void sml_ach_enable(bool on){if(!initialized)return;if(enabled==on)return;enabled=on;settings();if(on)activate();else{rl_ra_shutdown();status_text="RetroAchievements: disabled";}}
void sml_ach_login(const char* user,const char* password){if(!initialized)return;sml_ach_enable(true);rl_ra_login(user,password);}
void sml_ach_logout(){if(initialized){rl_ra_logout();status_text="RetroAchievements: signed out";}}
const char* sml_ach_status(){static std::string shown;shown=status_text;if(tainted)shown+="\nCheats/debug used: RetroAchievements paused until application restart.";return shown.c_str();}

#ifndef SML_ACH_NO_UI
static void draw_entry(const rl_ra_achievement_t* a,void*){Ui::TextWrapped("[%s] %s (%u)",a->group,a->title,a->points);Ui::TextWrapped("%s",a->description);if(a->progress&&*a->progress)Ui::TextUnformatted(a->progress);Ui::Separator();}
void sml_ach_draw_hud(){
    if(!toast.empty() && std::chrono::steady_clock::now()<toast_until){
        Ui::SetNextWindowBgAlpha(.9f);Ui::SetNextWindowPos(ImVec2(20,70),ImGuiCond_Always);
        if(Ui::Begin("RetroAchievements notification",nullptr,ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoFocusOnAppearing|ImGuiWindowFlags_NoNav|ImGuiWindowFlags_NoInputs)){Ui::TextWrapped("%s",toast.c_str());}Ui::End();
    }
}
void sml_ach_draw(){
    if(!Ui::CollapsingHeader("Achievements"))return;
    Ui::TextWrapped("Recomp Achievements: %s",rl_ach_connected()?"connected":"start through RecompLauncher for its achievement set");
    Ui::TextWrapped("RetroAchievements: Casual / Softcore only. Hardcore is unavailable.");
    if(tainted)Ui::TextWrapped("Cheats or debug changes were used. RetroAchievements is paused until the application restarts.");
    bool on=enabled;if(Ui::Checkbox("Enable RetroAchievements",&on))sml_ach_enable(on);
    Ui::TextWrapped("%s",sml_ach_status());
    static char user[128]={},password[256]={};
    if(enabled){
        if(*rl_ra_user()){Ui::Text("Signed in as: %s",rl_ra_user());if(Ui::Button("Sign out"))sml_ach_logout();}
        else{Ui::InputText("RetroAchievements user",user,sizeof user);Ui::InputText("Password",password,sizeof password,ImGuiInputTextFlags_Password);if(Ui::Button("Sign in")){sml_ach_login(user,password);wipe(password,sizeof password);}}
        if(Ui::TreeNode("RetroAchievements list")){rl_ra_list(draw_entry,nullptr);Ui::TreePop();}
    }
    Ui::TextWrapped("%s",RL_RA_CREDIT);
}
#else
void sml_ach_draw(){}
void sml_ach_draw_hud(){}
#endif
