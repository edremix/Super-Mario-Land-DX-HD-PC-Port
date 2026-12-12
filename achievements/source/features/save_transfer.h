#pragma once
struct GBContext;
// Host-thread only. 1/2 = checkpoint export/import, 3/4 = battery export/import.
int sml_save_transfer(GBContext* ctx, int operation, const char* utf8_path);
void sml_draw_save_menu(GBContext* ctx);
