#include "libspot32/ui/tui.h"
#include <stdio.h>
#include <string.h>
int spot32_progress_bar(long prog,long dur,int width,char *out,size_t n){
    if(!out||width<4||(size_t)width+3>n)return SPOT32_ERR_ARGUMENT;
    long filled=dur>0?(prog*(long)width)/dur:0;
    if(filled<0)filled=0;
    if(filled>width)filled=width;
    size_t o=0;out[o++]='[';
    for(int i=0;i<width;i++)out[o++]=i<filled?'#':'-';
    out[o++]=']';out[o]=0;return SPOT32_OK;
}
static void fmt_time(long ms,char *buf,size_t n){
    long s=ms/1000;snprintf(buf,n,"%ld:%02ld",s/60,s%60);
}
int spot32_render_tui(const spot32_now_playing *np,int width,char *out,size_t n){
    if(!np||!out)return SPOT32_ERR_ARGUMENT;
    if(width<20)width=20;
    if(width>80)width=80;
    char bar[96],t1[32],t2[32];
    spot32_progress_bar(np->progress_ms,np->duration_ms,width-14,bar,sizeof bar);
    fmt_time(np->progress_ms,t1,sizeof t1);fmt_time(np->duration_ms,t2,sizeof t2);
    int w=snprintf(out,n,
        "+- libspot32 %s\n| %s\n| %s - %s\n| %s %s / %s\n| [space] play/pause  [n] next  [p] prev  [q] quit\n",
        np->is_playing?"playing":"paused",np->track,np->artist,np->album,bar,t1,t2);
    return (w<0||(size_t)w>=n)?SPOT32_ERR_BUFFER:SPOT32_OK;
}
