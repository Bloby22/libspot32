#ifndef LIBSPOT32_CORE_TYPES_H
#define LIBSPOT32_CORE_TYPES_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef enum { SPOT32_OK=0, SPOT32_ERR_ARGUMENT=-1, SPOT32_ERR_BUFFER=-2,
               SPOT32_ERR_PARSE=-3, SPOT32_ERR_NOT_FOUND=-4 } spot32_status;
const char *spot32_strerror(int status);
#ifdef __cplusplus
}
#endif
#endif
