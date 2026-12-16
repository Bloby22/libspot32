#ifndef LIBSPOT32_CONFIG_CONFIG_H
#define LIBSPOT32_CONFIG_CONFIG_H
#include "libspot32/core/types.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { char client_id[128]; char redirect_uri[256]; char device_id[128];
                 char market[8]; int volume; } spot32_config;
void spot32_config_defaults(spot32_config *cfg);
int spot32_config_parse(const char *text, spot32_config *cfg);
#ifdef __cplusplus
}
#endif
#endif
