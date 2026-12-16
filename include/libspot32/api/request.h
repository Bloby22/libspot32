#ifndef LIBSPOT32_API_REQUEST_H
#define LIBSPOT32_API_REQUEST_H
#include "libspot32/core/types.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { char method[8]; char url[1024]; char body[512]; char content_type[64]; } spot32_request;
/* action: search, now, devices, play, pause, next, previous, volume.
   arg: query for search, device id for play, 0-100 for volume, else NULL. */
int spot32_build_request(const char *action, const char *arg, spot32_request *req);
#ifdef __cplusplus
}
#endif
#endif
