#ifndef LIBSPOT32_PARSE_JSON_H
#define LIBSPOT32_PARSE_JSON_H
#include "libspot32/core/types.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { char track[256]; char artist[256]; char album[256]; char device[128];
                 long progress_ms; long duration_ms; int is_playing; } spot32_now_playing;
int spot32_json_string(const char *json, const char *key, char *out, size_t out_size);
int spot32_json_long(const char *json, const char *key, long *out);
int spot32_json_bool(const char *json, const char *key, int *out);
int spot32_parse_now_playing(const char *json, spot32_now_playing *np);
#ifdef __cplusplus
}
#endif
#endif
