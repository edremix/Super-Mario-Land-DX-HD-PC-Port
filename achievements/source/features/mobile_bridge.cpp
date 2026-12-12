#ifdef __ANDROID__
#include <jni.h>
#include <atomic>
#include "features.h"
#include "save_transfer.h"
#include <mutex>
#include <string>
static std::mutex save_mutex;
static std::string save_path;
static int save_operation=0;
static std::atomic<int> save_result{0};
extern "C" JNIEXPORT jint JNICALL Java_io_gbrecompiled_mobile_MobileBridge_requestSave(JNIEnv* env,jclass,jint op,jstring path) {
    std::lock_guard<std::mutex> lock(save_mutex);
    if(save_operation||save_result.load()==0&& !save_path.empty())return -5;
    if(op<1||op>4||!path)return -1;
    const char* text=env->GetStringUTFChars(path,nullptr);if(!text)return -2;
    save_path=text;env->ReleaseStringUTFChars(path,text);save_operation=op;save_result.store(0);return 1;
}
extern "C" JNIEXPORT jint JNICALL Java_io_gbrecompiled_mobile_MobileBridge_saveResult(JNIEnv*,jclass) {return save_result.load();}
extern "C" void mobile_process_save(GBContext* ctx) {
    std::lock_guard<std::mutex> lock(save_mutex);
    if(!save_operation)return;
    int result=sml_save_transfer(ctx,save_operation,save_path.c_str());
    save_operation=0;save_path.clear();save_result.store(result);
}
static std::atomic<int> language_request{-1};
static std::atomic<int> aspect_request{-1}, cheat_request{-1}, speed_request{0}, rewind_request{0}, published{0};
extern "C" JNIEXPORT void JNICALL Java_io_gbrecompiled_mobile_MobileBridge_command(JNIEnv*,jclass,jint op,jint value) {
    switch(op) {
        case 0: gb_platform_features_input(value); break;
        case 1: aspect_request.store(value); break;
        case 2: cheat_request.store(value); break;
        case 3: speed_request.store(value); break;
        case 4: rewind_request.fetch_add(1); break;
        case 5: gb_platform_features_menu(value); break;
        case 6: language_request.store(value); break;
    }
}
extern "C" JNIEXPORT jint JNICALL Java_io_gbrecompiled_mobile_MobileBridge_state(JNIEnv*,jclass) { return published.load(); }
extern "C" int mobile_take_language() {return language_request.exchange(-1);}
extern "C" int mobile_take_aspect() { return aspect_request.exchange(-1); }
extern "C" int mobile_take_cheats() { return cheat_request.exchange(-1); }
extern "C" int mobile_take_speed() { return speed_request.exchange(0); }
extern "C" int mobile_take_rewind() { return rewind_request.exchange(0); }
extern "C" void mobile_publish(int value) { published.store(value); }
#endif
