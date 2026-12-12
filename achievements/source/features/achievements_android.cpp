#ifdef __ANDROID__
#include "achievements.h"
#include "rl_retroachievements.h"
#include "rl_achievements.h"
#include <SDL.h>
#include <jni.h>
#include <map>
#include <mutex>
#include <string>
#include <sstream>
#include <algorithm>
namespace {
std::mutex guard;
jclass bridge=nullptr;
struct Request{rl_ra_http_done_fn done;void* token;};
std::map<jlong,Request> requests;
jlong serial=0;
int command=0;
std::string username,password,published="Starting achievements…";
void http(const char* url,const char* post,const char* type,const char* agent,rl_ra_http_done_fn done,void* token,void*){
    auto env=static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());jclass target;
    {std::lock_guard<std::mutex> lock(guard);target=bridge;}
    if(!env||!target){done(token,-1,nullptr,0);return;}
    auto method=env->GetStaticMethodID(target,"request","(JLjava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V");
    if(!method||env->ExceptionCheck()){env->ExceptionClear();done(token,-1,nullptr,0);return;}
    jlong id;{std::lock_guard<std::mutex> lock(guard);id=++serial;requests[id]={done,token};}
    auto a=env->NewStringUTF(url),b=post?env->NewStringUTF(post):nullptr,c=env->NewStringUTF(type?type:""),d=env->NewStringUTF(agent?agent:"");
    env->CallStaticVoidMethod(target,method,id,a,b,c,d);
    env->DeleteLocalRef(a);if(b)env->DeleteLocalRef(b);env->DeleteLocalRef(c);env->DeleteLocalRef(d);
    if(env->ExceptionCheck()){
        env->ExceptionClear();Request r{};{std::lock_guard<std::mutex> lock(guard);auto it=requests.find(id);if(it!=requests.end()){r=it->second;requests.erase(it);}}
        if(r.done)r.done(r.token,-1,nullptr,0);
    }
}
std::string text(JNIEnv* env,jstring s){if(!s)return {};const char* p=env->GetStringUTFChars(s,nullptr);if(!p)return {};std::string result=p;env->ReleaseStringUTFChars(s,p);return result;}
void entry(const rl_ra_achievement_t* a,void* ud){auto out=static_cast<std::ostringstream*>(ud);*out<<"\n["<<a->group<<"] "<<a->title<<" ("<<a->points<<")\n"<<a->description<<"\n";}
}
extern "C" JNIEXPORT void JNICALL Java_io_gbrecompiled_mobile_AchievementBridge_bind(JNIEnv* env,jclass cls){std::lock_guard<std::mutex> lock(guard);if(!bridge)bridge=static_cast<jclass>(env->NewGlobalRef(cls));}
extern "C" JNIEXPORT void JNICALL Java_io_gbrecompiled_mobile_AchievementBridge_complete(JNIEnv* env,jclass,jlong id,jint status,jbyteArray body){
    Request r{};{std::lock_guard<std::mutex> lock(guard);auto it=requests.find(id);if(it==requests.end())return;r=it->second;requests.erase(it);}
    jsize n=body?env->GetArrayLength(body):0;jbyte* p=body?env->GetByteArrayElements(body,nullptr):nullptr;
    r.done(r.token,status,reinterpret_cast<const char*>(p),n);if(p)env->ReleaseByteArrayElements(body,p,JNI_ABORT);
}
extern "C" JNIEXPORT void JNICALL Java_io_gbrecompiled_mobile_AchievementBridge_command(JNIEnv* env,jclass,jint op,jstring user,jstring secret){
    std::lock_guard<std::mutex> lock(guard);if(command)return;
    username=text(env,user);password=text(env,secret);command=op;
}
extern "C" JNIEXPORT jstring JNICALL Java_io_gbrecompiled_mobile_AchievementBridge_state(JNIEnv* env,jclass){std::lock_guard<std::mutex> lock(guard);return env->NewStringUTF(published.c_str());}
void sml_ach_android_http(){rl_ra_set_http(http,nullptr);}
void sml_ach_android_poll(){
    int op;std::string user,secret;{std::lock_guard<std::mutex> lock(guard);op=command;command=0;user.swap(username);secret.swap(password);}
    if(op==1)sml_ach_login(user.c_str(),secret.c_str());else if(op==2)sml_ach_logout();else if(op==3)sml_ach_enable(false);else if(op==4)sml_ach_enable(true);
    volatile char* p=secret.empty()?nullptr:&secret[0];for(size_t i=0;i<secret.size();i++)p[i]=0;secret.clear();
    std::ostringstream out;out<<"Recomp Achievements: "<<(rl_ach_connected()?"connected":"start through RecompLauncher")<<"\n"<<sml_ach_status()<<"\nCasual / Softcore only.\n"<<RL_RA_CREDIT<<"\n";
    rl_ra_list(entry,&out);{std::lock_guard<std::mutex> lock(guard);published=out.str();}
}
void sml_ach_android_notice(const char* message){
    auto env=static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());jclass target;{std::lock_guard<std::mutex> lock(guard);target=bridge;}
    if(!env||!target)return;auto method=env->GetStaticMethodID(target,"notice","(Ljava/lang/String;)V");
    if(method){auto value=env->NewStringUTF(message);env->CallStaticVoidMethod(target,method,value);env->DeleteLocalRef(value);}
    if(env->ExceptionCheck())env->ExceptionClear();
}
#endif
