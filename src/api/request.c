#include "libspot32/api/request.h"
#include "libspot32/core/encode.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BASE "https://api.spotify.com/v1"
static int set(spot32_request*r,const char*m,const char*u){
    memset(r,0,sizeof*r);snprintf(r->method,sizeof r->method,"%s",m);
    return snprintf(r->url,sizeof r->url,"%s",u)>=(int)sizeof r->url?SPOT32_ERR_BUFFER:SPOT32_OK;
}
int spot32_build_request(const char *action,const char *arg,spot32_request *r){
    if(!action||!r)return SPOT32_ERR_ARGUMENT;
    char buf[1024],enc[768];
    if(!strcmp(action,"now"))return set(r,"GET",BASE "/me/player/currently-playing");
    if(!strcmp(action,"devices"))return set(r,"GET",BASE "/me/player/devices");
    if(!strcmp(action,"pause"))return set(r,"PUT",BASE "/me/player/pause");
    if(!strcmp(action,"next"))return set(r,"POST",BASE "/me/player/next");
    if(!strcmp(action,"previous"))return set(r,"POST",BASE "/me/player/previous");
    if(!strcmp(action,"search")){
        if(!arg||spot32_url_encode(arg,enc,sizeof enc))return SPOT32_ERR_ARGUMENT;
        snprintf(buf,sizeof buf,BASE "/search?type=track&limit=20&q=%s",enc);
        return set(r,"GET",buf);
    }
    if(!strcmp(action,"play")){
        if(arg&&*arg){if(spot32_url_encode(arg,enc,sizeof enc))return SPOT32_ERR_BUFFER;
            snprintf(buf,sizeof buf,BASE "/me/player/play?device_id=%s",enc);}
        else snprintf(buf,sizeof buf,BASE "/me/player/play");
        return set(r,"PUT",buf);
    }
    if(!strcmp(action,"volume")){
        if(!arg)return SPOT32_ERR_ARGUMENT;
        long v=strtol(arg,NULL,10);if(v<0)v=0;if(v>100)v=100;
        snprintf(buf,sizeof buf,BASE "/me/player/volume?volume_percent=%ld",v);
        return set(r,"PUT",buf);
    }
    return SPOT32_ERR_ARGUMENT;
}
