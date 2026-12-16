#include "libspot32/spot32.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static char *read_all(FILE *f){size_t cap=8192,len=0;char *b=malloc(cap);
    if(!b)return NULL;size_t r;
    while((r=fread(b+len,1,cap-len-1,f))>0){len+=r;
        if(cap-len<1024){cap*=2;b=realloc(b,cap);if(!b)return NULL;}}
    b[len]=0;return b;}
static void usage(void){
    puts("spot32 - Spotify terminal client core\n"
         "  spot32 auth-url <client_id> <redirect_uri> <verifier>\n"
         "  spot32 request <search|now|devices|play|pause|next|previous|volume> [arg]\n"
         "  spot32 now            read currently-playing JSON from stdin, render TUI\n"
         "  spot32 tui-demo       render a demo screen\n"
         "  spot32 config-check   read key=value config from stdin\n"
         "Send requests with: curl -H \"Authorization: Bearer $SPOTIFY_TOKEN\" <url>");
}
int main(int argc,char **argv){
    if(argc<2){usage();return 2;}
    if(!strcmp(argv[1],"auth-url")&&argc==5){
        char chal[128],url[2048];
        if(spot32_pkce_challenge(argv[4],chal,sizeof chal)||
           spot32_auth_url(argv[2],argv[3],chal,"spot32",url,sizeof url)){fputs("error\n",stderr);return 1;}
        puts(url);return 0;}
    if(!strcmp(argv[1],"request")&&argc>=3){
        spot32_request r;
        if(spot32_build_request(argv[2],argc>3?argv[3]:NULL,&r)){fputs("unknown action\n",stderr);return 1;}
        printf("%s %s\n",r.method,r.url);return 0;}
    if(!strcmp(argv[1],"now")){
        char *json=read_all(stdin);if(!json)return 1;
        spot32_now_playing np;int rc=spot32_parse_now_playing(json,&np);free(json);
        if(rc){fprintf(stderr,"parse: %s\n",spot32_strerror(rc));return 1;}
        char screen[1024];spot32_render_tui(&np,60,screen,sizeof screen);fputs(screen,stdout);return 0;}
    if(!strcmp(argv[1],"tui-demo")){
        spot32_now_playing np={"Bila Nula","Reznik","Demo","terminal",65000,214000,1};
        char screen[1024];spot32_render_tui(&np,60,screen,sizeof screen);fputs(screen,stdout);return 0;}
    if(!strcmp(argv[1],"config-check")){
        char *text=read_all(stdin);if(!text)return 1;
        spot32_config c;spot32_config_parse(text,&c);free(text);
        printf("client_id=%s\nredirect_uri=%s\ndevice_id=%s\nmarket=%s\nvolume=%d\n",
               c.client_id,c.redirect_uri,c.device_id,c.market,c.volume);return 0;}
    usage();return 2;
}
