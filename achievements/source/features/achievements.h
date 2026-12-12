#pragma once
#include <stddef.h>
#include <stdint.h>
struct GBContext;
void sml_ach_prepare(struct GBContext*);
void sml_ach_frame(struct GBContext*);
void sml_ach_poll(void);
void sml_ach_host_event(struct GBContext*, const char*);
void sml_ach_draw(void);
void sml_ach_draw_hud(void);
void sml_ach_enable(bool);
void sml_ach_login(const char*, const char*);
void sml_ach_logout(void);
const char* sml_ach_status(void);
uint32_t sml_ach_read(uint32_t, uint8_t*, uint32_t, void*);
