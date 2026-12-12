#pragma once
#ifdef __cplusplus
extern "C" {
#endif
struct GBContext;
void gb_platform_features_speed(int percent);
int gb_platform_features_speed_get(void);
int gb_platform_features_controller(void);
int gb_platform_features_controller_id(void);
void gb_platform_features_scale(int aspect);
void gb_platform_features_viewport(int* w,int* h,int* window_w,int* window_h);
void sml1_view_init(struct GBContext* ctx);
int sml1_view_debug(int id);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif
void gb_platform_features_input(unsigned mask);
void gb_platform_features_menu(int open);
#ifdef __cplusplus
}
#endif
