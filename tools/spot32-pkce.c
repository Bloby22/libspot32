#include "libspot32/spot32.h"
#include <stdio.h>
/* Prints a PKCE verifier (from /dev/urandom) and its S256 challenge. */
int main(void){
    unsigned char raw[32];FILE *f=fopen("/dev/urandom","rb");
    if(!f||fread(raw,1,sizeof raw,f)!=sizeof raw){fputs("no randomness\n",stderr);return 1;}
    fclose(f);
    char verifier[128],challenge[128];
    spot32_base64url_encode(raw,sizeof raw,verifier,sizeof verifier);
    spot32_pkce_challenge(verifier,challenge,sizeof challenge);
    printf("verifier=%s\nchallenge=%s\n",verifier,challenge);
    return 0;
}
