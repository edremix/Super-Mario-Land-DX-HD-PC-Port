#include "gb_ui_i18n.h"
#include "features.h"
#include "achievements.h"
#include "save_transfer.h"
#include "gbrt.h"
#include "game_extras.h"
#include "gb_custom_view.h"
#include "gb_snapshot.h"
#include "gb_host_paths.h"
#include "platform_sdl.h"
#include "cheats.h"
#include "gb_debug_json.h"
#include "imgui.h"
#include <SDL.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>


#ifdef __ANDROID__
extern "C" int mobile_take_language(),mobile_take_aspect(),mobile_take_cheats(),mobile_take_speed(),mobile_take_rewind();
extern "C" void mobile_publish(int);
extern "C" void mobile_process_save(GBContext*);
#endif
static GBContext* context;
static int aspect;
static int loaded;
static bool f2_down;
static SDL_Joystick* virtual_pad;
static int virtual_index=-1;
static const char* names[] = {"Original (10:9)","4:3","16:9","Entfernt","Entfernt","Full screen (stretched)"};
static bool valid_aspect(int value) { return value==0 || value==1 || value==2 || value==5; }
#ifdef FEATURE_GAME2
static const char* game_id = "SML2_DX";
#else
static const char* game_id = "SML_DX";
#endif
static void preferences(bool save) {
    char file[1024]; gb_host_state_path("spieloptionen.ini",file,sizeof file);
    FILE* f = fopen(file,save ? "w" : "r");
    if (!f) return;
    if (save) fprintf(f,"aspect=%d\n",aspect);
    else { int value=0; if(fscanf(f,"aspect=%d",&value)==1 && valid_aspect(value)) aspect=value; }
    fclose(f);
}
static void set_aspect(int value, bool save) {
    if (!valid_aspect(value)) return;
    if (context && value!=aspect) gb_rewind_clear(context);
    aspect=value;
    gb_custom_requested_width=0;
    gb_platform_features_scale(value);
    if(save) preferences(true);
}
void game_on_init(GBContext* ctx) {
    sml_ach_prepare(ctx);
    context=ctx; loaded=0; aspect=0; f2_down=false;
    preferences(false);
    if(const char* env=getenv("SML_ASPECT")) {
        for(int i=0;i<6;i++) if(valid_aspect(i) && (!strcmp(env,names[i]) || (i==0 && !strcmp(env,"original")) ||
            (i==5 && !strcmp(env,"full")))) aspect=i;
    }
    gb_custom_requested_width=0;
    gb_custom_width=160;
    gb_platform_features_scale(aspect);
    fprintf(stderr,"[FEATURES] %s, aspect=%s, rewind=enabled\n",game_id,names[aspect]);
}
void game_on_frame(GBContext* ctx) {
    sml_ach_poll();
    if(!ctx || !ctx->rom_size) return;
    if(!loaded) { gb_platform_set_game_id(ctx,game_id); loaded=1; }
#ifdef __ANDROID__
    mobile_process_save(ctx);
    int new_language=mobile_take_language(); if(new_language>=0)gb_ui_set_language(new_language);
    int requested=mobile_take_aspect(); if(requested>=0) set_aspect(requested,true);
    requested=mobile_take_cheats(); if(requested>=0) for(int i=0;i<gb_cheats_count();i++) gb_cheats_set_enabled(ctx,i,(requested&(1<<i))!=0);
    requested=mobile_take_speed(); if(requested) gb_platform_features_speed(requested);
    if(mobile_take_rewind()) gb_platform_rewind(ctx,20);
    int mask=0; for(int i=0;i<gb_cheats_count();i++) if(gb_cheats_get(i)->enabled) mask|=1<<i;
    mobile_publish(aspect | (mask<<4) | (gb_platform_features_speed_get()>100 ? 1024 : 0));
#endif
    const Uint8* keys=SDL_GetKeyboardState(nullptr);
    bool down=keys && keys[SDL_SCANCODE_F2];
    if(down && !f2_down) {
#ifdef __ANDROID__
        set_aspect(aspect==0 ? 5 : 0,true);
#else
        set_aspect((aspect+1)%3,true);
#endif
    }
    f2_down=down;
}
void game_draw_overlay(GBContext* ctx) {
    sml_ach_draw();
    int language=gb_ui_language();
    if(Ui::Combo("Language",&language,"English\0Deutsch\0")) gb_ui_set_language(language);
    sml_draw_save_menu(ctx);
    if(!Ui::CollapsingHeader("Game options",ImGuiTreeNodeFlags_DefaultOpen)) return;
#ifdef __ANDROID__
    int mode=aspect==0 ? 0 : 1;
    if(Ui::Combo("Aspect ratio",&mode,"Original\0Full screen (stretched)\0")) set_aspect(mode ? 5 : 0,true);
#else
    int mode=aspect;
    if(Ui::Combo("Aspect ratio",&mode,names,3)) set_aspect(mode,true);
#endif
    Ui::TextWrapped("The original image is stretched to the selected aspect ratio.");
    Ui::Text("Gamepad: %s",gb_platform_features_controller() ? "connected" : "not detected");
    bool fast=gb_platform_features_speed_get()>100;
    if(Ui::Checkbox("Fast-forward 4x",&fast)) gb_platform_features_speed(fast?400:100);
    if(Ui::Button("Rewind one second")) gb_platform_rewind(ctx,20);
    GBRewindInfo info=gb_rewind_info(ctx);
    Ui::Text("Rewind: %.1f s available",info.count*3.0/59.7275);
    Ui::TextWrapped("Halten: R / linker Trigger = Rewind; Tab / rechter Trigger = Schnellvorlauf. F2 = Aspect ratio.");
    Ui::Separator();
    Ui::TextUnformatted("Cheats (toggle individually)");
    for(int i=0;i<gb_cheats_count();i++) {
        const GBCheat* c=gb_cheats_get(i); bool enabled=c->enabled;
        Ui::PushID(i);
        if(Ui::Checkbox(c->description,&enabled)) gb_cheats_set_enabled(ctx,i,enabled);
        Ui::PopID();
    }
    if(Ui::Button("Disable all cheats")) gb_cheats_disable_all(ctx);
}
void game_post_frame(GBContext* ctx) { sml_ach_frame(ctx); }
void game_on_host_event(GBContext* ctx,const char* event) { sml_ach_host_event(ctx,event); }
void game_draw_hud(GBContext* ctx) { (void)ctx;sml_ach_draw_hud(); }
static int json_int(const char* json,const char* key,int fallback) {
    char s[32]; return gb_debug_json_get(json,key,s,sizeof s) ? atoi(s) : fallback;
}
int game_handle_debug_cmd(const char* cmd,int id,const char* json) {
    if(!strcmp(cmd,"features_save")) {
        char path[2048]={};gb_debug_json_get(json,"path",path,sizeof path);
        int result=sml_save_transfer(context,json_int(json,"operation",0),path);
        gb_debug_server_send_fmt("{\"id\":%d,\"ok\":%s,\"result\":%d}",id,result==1?"true":"false",result);return 1;
    }
    if(!strcmp(cmd,"features_virtual_pad")) {
        int enable=json_int(json,"enable",-1);
        if(enable==1 && !virtual_pad) {
            SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);
            virtual_index=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,15,0);
            if(virtual_index>=0) virtual_pad=SDL_JoystickOpen(virtual_index);
            if(virtual_pad) {SDL_JoystickSetVirtualAxis(virtual_pad,4,-32768);SDL_JoystickSetVirtualAxis(virtual_pad,5,-32768);}
        }
        int axis=json_int(json,"axis",-1);
        if(virtual_pad && axis>=0 && axis<6) SDL_JoystickSetVirtualAxis(virtual_pad,axis,(Sint16)json_int(json,"value",-32768));
        if(enable==0 && virtual_pad) {
            SDL_JoystickID instance=SDL_JoystickInstanceID(virtual_pad);
            for(int i=0;i<SDL_NumJoysticks();i++) if(SDL_JoystickGetDeviceInstanceID(i)==instance) {
                SDL_JoystickDetachVirtual(i); break;
            }
            SDL_JoystickClose(virtual_pad);virtual_pad=nullptr;virtual_index=-1;
        }
    } else if(!strcmp(cmd,"features_set")) {
        sml_ach_host_event(context,"debug");
        set_aspect(json_int(json,"aspect",aspect),false);
        int language=json_int(json,"language",-1); if(language>=0)gb_ui_set_language(language);
        int menu=json_int(json,"mobile_menu",-1); if(menu>=0) gb_platform_features_menu(menu);
        int input=json_int(json,"mobile_input",-1); if(input>=0) gb_platform_features_input((unsigned)input);
        int speed=json_int(json,"speed",0); if(speed) gb_platform_features_speed(speed);
        int cheat=json_int(json,"cheat",-1);
        if(cheat>=0 && cheat<gb_cheats_count()) gb_cheats_set_enabled(context,cheat,json_int(json,"enabled",0)!=0);
        if(json_int(json,"apply_cheats",0)) gb_cheats_tick(context);
    } else if(strcmp(cmd,"features_state")) return 0;
    GBRewindInfo r=gb_rewind_info(context);
    unsigned mask=0;
    for(int i=0;i<gb_cheats_count() && i<32;i++) if(gb_cheats_get(i)->enabled) mask|=1u<<i;
    int vw=0,vh=0,ww=0,wh=0; gb_platform_features_viewport(&vw,&vh,&ww,&wh);
    gb_debug_server_send_fmt("{\"language\":%d,\"viewport_w\":%d,\"viewport_h\":%d,\"window_w\":%d,\"window_h\":%d,\"id\":%d,\"ok\":true,\"aspect\":%d,\"width\":%d,\"speed\":%d,\"controller\":%d,\"controller_id\":%d,\"virtual_id\":%d,\"cheats\":%d,\"enabled\":%u,\"rewind\":%u,\"restores\":%llu}",
        gb_ui_language(),vw,vh,ww,wh,id,aspect,gb_custom_width,gb_platform_features_speed_get(),gb_platform_features_controller(),gb_platform_features_controller_id(),virtual_pad?SDL_JoystickInstanceID(virtual_pad):-1,gb_cheats_count(),mask,r.count,(unsigned long long)r.restores);
    return 1;
}
