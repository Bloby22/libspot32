#ifndef LIBSPOT32_UI_TUI_H
#define LIBSPOT32_UI_TUI_H
#include "libspot32/parse/json.h"
#ifdef __cplusplus
extern "C" {
#endif
int spot32_progress_bar(long progress_ms, long duration_ms, int width, char *out, size_t out_size);
int spot32_render_tui(const spot32_now_playing *np, int width, char *out, size_t out_size);
#ifdef __cplusplus
}
#endif
#endif
