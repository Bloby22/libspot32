#ifndef LIBSPOT32_CORE_ENCODE_H
#define LIBSPOT32_CORE_ENCODE_H
#include "libspot32/core/types.h"
#ifdef __cplusplus
extern "C" {
#endif
int spot32_url_encode(const char *in, char *out, size_t out_size);
int spot32_base64url_encode(const unsigned char *in, size_t len, char *out, size_t out_size);
void spot32_sha256(const unsigned char *data, size_t len, unsigned char out[32]);
int spot32_pkce_challenge(const char *verifier, char *out, size_t out_size);
int spot32_auth_url(const char *client_id, const char *redirect_uri,
                    const char *challenge, const char *state, char *out, size_t out_size);
#ifdef __cplusplus
}
#endif
#endif
