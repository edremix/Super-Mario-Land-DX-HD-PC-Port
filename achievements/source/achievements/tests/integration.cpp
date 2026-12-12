#include "gbrt.h"
#include "gb_snapshot.h"
#include "gb_host_paths.h"
#include "game_extras.h"
#include "cheats.h"
#include "rl_achievements.h"
#include "rl_retroachievements.h"
#include "../../features/achievements.h"
#include "../../features/save_transfer.h"
#include "../../features/features.h"
#include <cassert>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <windows.h>
#include <crtdbg.h>
#ifdef FEATURE_GAME2
static const char* sha="1dd604a91b9ee99ef381cc795da3ae28c72d04ba9de78b355df829e56ce49c46";
static const char* hash="946a4a60bbd5328ca2250d5f9f0606c7";
static const char* game="SML2_DX";
#define COIN "A262"
static void set_coin(GBContext* c,int n){c->eram[0x262]=uint8_t((n/10%10)*16+n%10);c->eram[0x263]=uint8_t(n/100);}
static void play(GBContext* c){c->hram[0x1b]=4;c->eram[0x2ce]=0;}
#else
static const char* sha="cc71de49e45c331c4a2aeb70ccc5bcb4dfb182b7ba4ec584290bf045ab8bf258";
static const char* hash="b45f850d25943a636d9999f90a2bbaa8";
static const char* game="SML_DX";
#define COIN "FFFA"
static void set_coin(GBContext* c,int n){c->hram[0x7a]=uint8_t((n/10%10)*16+n%10);}
static void play(GBContext* c){c->hram[0x33]=0;c->hram[0x34]=0x11;c->hram[0x1f]=0;}
#endif
static unsigned awards=0;static bool saw_hash=false,hardcore=false;
static const char* SET="{\"Success\":true,\"GameId\":99999,\"Title\":\"Synthetic integration fixture\",\"ConsoleId\":4,\"ImageIconUrl\":\"\",\"RichPresenceGameId\":99999,\"RichPresencePatch\":\"\",\"Sets\":[{\"AchievementSetId\":1111,\"GameId\":99999,\"Title\":null,\"Type\":\"core\",\"ImageIconUrl\":\"\",\"Achievements\":["
"{\"ID\":101,\"Title\":\"Fixture one\",\"Description\":\"Five\",\"Flags\":3,\"Points\":5,\"MemAddr\":\"0xH" COIN "=5\",\"Author\":\"Fixture\",\"BadgeName\":\"00001\",\"Created\":1367266583,\"Modified\":1376929305},"
"{\"ID\":102,\"Title\":\"Fixture partial\",\"Description\":\"Three hits\",\"Flags\":3,\"Points\":5,\"MemAddr\":\"0xH" COIN "=7.3.\",\"Author\":\"Fixture\",\"BadgeName\":\"00002\",\"Created\":1367266583,\"Modified\":1376929305},"
"{\"ID\":103,\"Title\":\"Fixture held\",\"Description\":\"Fifty\",\"Flags\":3,\"Points\":5,\"MemAddr\":\"0xH" COIN "=80\",\"Author\":\"Fixture\",\"BadgeName\":\"00003\",\"Created\":1367266583,\"Modified\":1376929305}],\"Leaderboards\":[]}]}";
static void http(const char*,const char* post,const char*,const char* ua,rl_ra_http_done_fn done,void* token,void*){
    std::string p=post?post:"",answer;const char* body="{\"Success\":true}";
    assert(strstr(ua,"SuperMarioLand")&&strstr(ua,"/2.4.0"));
    if(p.find("r=login2")!=std::string::npos)body="{\"Success\":true,\"User\":\"IntegrationFixture\",\"Token\":\"FAKE-TEST-TOKEN\",\"Score\":0,\"SoftcoreScore\":0,\"Messages\":0}";
    else if(p.find("r=achievementsets")!=std::string::npos){assert(p.find(hash)!=std::string::npos);saw_hash=true;body=SET;}
    else if(p.find("r=startsession")!=std::string::npos)body="{\"Success\":true,\"Unlocks\":[],\"HardcoreUnlocks\":[]}";
    else if(p.find("r=awardachievement")!=std::string::npos){awards++;assert(p.find("h=0")!=std::string::npos);answer="{\"Success\":true,\"Score\":0,\"SoftcoreScore\":5,\"AchievementID\":"+std::string(p.find("a=102")!=std::string::npos?"102":p.find("a=103")!=std::string::npos?"103":"101")+",\"AchievementsRemaining\":2}";body=answer.c_str();}
    if(p.find("h=1")!=std::string::npos)hardcore=true;
    done(token,200,body,strlen(body));
}
extern "C" void game_on_host_event(GBContext* c,const char* e){sml_ach_host_event(c,e);}
extern "C" void gb_dispatch(GBContext*,uint16_t){assert(!"synthetic memory tests must never execute guest code");}
static void frame(GBContext* c,int n=1){while(n--){++c->completed_frames;sml_ach_frame(c);}}
static size_t extra_size(GBContext*){return 4;}
static bool extra_save(GBContext*,void* p,size_t n){if(n!=4)return false;memcpy(p,"TEST",4);return true;}
static bool extra_valid(GBContext*,const void* p,size_t n){return n==4&&!memcmp(p,"TEST",4);}
static int extra_restored=0;
static void extra_load(GBContext*,const void*,size_t){extra_restored++;}
int main(int argc,char** argv){
    _set_error_mode(_OUT_TO_STDERR);
    _set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);
    assert(argc==3);std::filesystem::path folder=std::filesystem::absolute(argv[1]);std::filesystem::create_directories(folder);
    _putenv_s("GBRECOMP_STATE_DIR",folder.string().c_str());_putenv_s("RL_SESSION","");_putenv_s("RL_ACH_TEST",std::filesystem::absolute(argv[2]).string().c_str());
    _putenv_s("RL_ACH_TEST_LOG",(folder/"recomp-test.log").string().c_str());gb_host_paths_reset();
    GBContext* c=gb_context_create(nullptr);assert(c);c->rom_size=32768;c->rom=static_cast<uint8_t*>(calloc(1,c->rom_size));
#ifdef FEATURE_GAME2
    c->eram_size=8192;
#else
    c->eram_size=2048;
#endif
    c->eram=static_cast<uint8_t*>(calloc(1,c->eram_size));gb_context_set_save_id(c,game);
    for(unsigned i=0;i<32;i++){unsigned n;sscanf(sha+i*2,"%2x",&n);c->rom_sha256[i]=uint8_t(n);}
    c->config.model=GB_MODEL_CGB;c->rom_bank=1;
    const GBSnapshotExtension extension={"fixture-game",1,extra_size,extra_save,extra_valid,extra_load};assert(gb_snapshot_set_extension(&extension));
    uint8_t* old=nullptr;size_t old_size=0;assert(gb_snapshot_serialize(c,&old,&old_size)); // legacy state, no host trailer
    c->wram[0x1000]=0x31;c->wram[0x2000]=0x72;c->wram_bank=7;c->hram[0x7e]=0x55;c->io[0x80]=0x66;
    uint8_t buf[8];assert(sml_ach_read(0xd000,buf,1,c)==1&&buf[0]==0x31);assert(sml_ach_read(0x10000,buf,1,c)==1&&buf[0]==0x72);
    assert(sml_ach_read(0xfffe,buf,2,c)==2&&buf[0]==0x55&&buf[1]==0x66);assert(!sml_ach_read(0xfea0,buf,1,c));assert(!sml_ach_read(0xffffffff,buf,2,c));
    rl_ra_set_http(http,nullptr);sml_ach_prepare(c);play(c);set_coin(c,0);frame(c);sml_ach_login("IntegrationFixture","not-a-real-password");frame(c,12);
    assert(rl_ra_status()==RL_RA_ACTIVE&&saw_hash&&!hardcore);
    set_coin(c,5);frame(c,3);assert(awards==1);
    set_coin(c,6);frame(c);assert(gb_rewind_enable(c,10,1024*1024));assert(gb_rewind_capture(c));
    uint8_t* checkpoint=nullptr;size_t checkpoint_size=0;assert(gb_snapshot_serialize(c,&checkpoint,&checkpoint_size));assert(checkpoint_size>old_size);
    set_coin(c,7);frame(c,2);assert(awards==1);assert(gb_rewind_capture(c));assert(gb_rewind_step(c,1));assert(extra_restored>0);
    frame(c);set_coin(c,7);frame(c,2);assert(awards==1);frame(c,2);assert(awards==2); // partial rule was restored, not kept from abandoned future
    std::vector<uint8_t> broken(checkpoint,checkpoint+checkpoint_size);broken[broken.size()-53]^=1;c->wram[5]=0xa7;
    assert(!gb_snapshot_deserialize(c,broken.data(),broken.size()));assert(c->wram[5]==0xa7);
    assert(gb_snapshot_deserialize(c,old,old_size));frame(c,2);assert(awards==2);
    // A checkpoint already at the ending/high coin count must not create
    // fresh Recomp events just because it was imported.
    set_coin(c,25);
#ifdef FEATURE_GAME2
    c->hram[0x1b]=0x12;c->eram[0x2d5]=1;
#else
    c->hram[0x33]=0x2e;c->hram[0x34]=0x43;
#endif
    uint8_t* finished=nullptr;size_t finished_size=0;assert(gb_snapshot_serialize(c,&finished,&finished_size));
    auto finished_file=folder/"finished.smlsave";std::ofstream finished_out(finished_file,std::ios::binary);finished_out.write(reinterpret_cast<char*>(finished),finished_size);finished_out.close();free(finished);
    assert(sml_save_transfer(c,2,finished_file.string().c_str())==1);frame(c,3);
    {std::ifstream input(folder/"recomp-test.log");std::string log((std::istreambuf_iterator<char>(input)),{});assert(log.find("ending_reached")==std::string::npos);assert(log.find("twentyfive_live_coins")==std::string::npos);}
    play(c);set_coin(c,0);frame(c);for(int n=1;n<=26;n++){set_coin(c,n);frame(c);}
#ifdef FEATURE_GAME2
    c->eram[0x2d5]=1;c->hram[0x1b]=0x12;
#else
    c->hram[0x34]=0x43;c->hram[0x33]=0x2d;frame(c);c->hram[0x33]=0x2e;
#endif
    frame(c);
    std::filesystem::path cheat_dir=folder/"cheats"/game;std::filesystem::create_directories(cheat_dir);
    std::ofstream(cheat_dir/"fixture.cht")<<"cheats = 1\ncheat0_desc = \"Synthetic test cheat\"\ncheat0_code = \"0199FAFF\"\ncheat0_enable = false\n";
    gb_cheats_load(game);assert(gb_cheats_count()>0);gb_cheats_set_enabled(c,0,true);set_coin(c,50);frame(c,4);assert(awards==2);
    gb_cheats_disable_all(c);set_coin(c,0);frame(c);set_coin(c,50);frame(c,4);assert(awards==2);
    gb_platform_features_speed(400);frame(c);gb_platform_features_speed(100);frame(c);
    auto invalid=folder/"invalid.sav";std::ofstream(invalid)<<"bad";assert(sml_save_transfer(c,4,invalid.string().c_str())<0);
    auto battery=folder/"battery.sav";std::vector<uint8_t> bytes(c->eram_size,0);bytes[0]=42;std::ofstream file(battery,std::ios::binary);file.write(reinterpret_cast<char*>(bytes.data()),bytes.size());file.close();assert(sml_save_transfer(c,4,battery.string().c_str())==1);frame(c);assert(awards==2);
    sml_ach_logout();sml_ach_host_event(c,"shutdown");gb_snapshot_set_extension(nullptr);free(old);free(checkpoint);gb_context_destroy(c);
    std::ifstream log(folder/"recomp-test.log");std::string lines((std::istreambuf_iterator<char>(log)),{});
    for(const char* item:{"coin_found","ten_live_coins","twentyfive_live_coins","ending_reached","state_restore","cheats","save_import","speedhack"})assert(lines.find(item)!=std::string::npos);
    assert(lines.find("PROBLEM:")==std::string::npos);
    printf("PASS %s: GB memory mapping, correct hash, Casual RA unlocks, partial progress rewind, legacy/corrupt states, original Recomp events, cheats and battery import\n",game);
}
