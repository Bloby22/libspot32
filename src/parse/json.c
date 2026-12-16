#include "libspot32/parse/json.h"
#include <stdlib.h>
#include <string.h>
/* Minimal field extraction for Spotify responses, not a general JSON parser. */
static const char *find_key(const char *json,const char *key){
    char pat[128];size_t kl=strlen(key);
    if(kl+3>=sizeof pat)return NULL;
    pat[0]='"';memcpy(pat+1,key,kl);pat[kl+1]='"';pat[kl+2]=0;
    const char *p=json;
    while((p=strstr(p,pat))!=NULL){const char *q=p+kl+2;
        while(*q==' '||*q=='\t'||*q=='\n'||*q=='\r')q++;
        if(*q==':'){q++;while(*q==' '||*q=='\t'||*q=='\n'||*q=='\r')q++;return q;}
        p+=kl+2;}
    return NULL;
}
int spot32_json_string(const char *json,const char *key,char *out,size_t n){
    if(!json||!key||!out||!n)return SPOT32_ERR_ARGUMENT;
    const char *p=find_key(json,key);if(!p)return SPOT32_ERR_NOT_FOUND;
    if(*p!='"')return SPOT32_ERR_PARSE;
    p++;
    size_t o=0;
    while(*p&&*p!='"'){
        unsigned char c=(unsigned char)*p++;
        if(c=='\\'&&*p){char e=*p++;
            if(e=='n')c='\n';else if(e=='t')c='\t';else if(e=='r')c='\r';
            else if(e=='u'){ /* keep ASCII \u00XX, skip others as '?' */
                unsigned v=0;int ok=1;
                for(int i=0;i<4;i++){char h=p[i];v<<=4;
                    if(h>='0'&&h<='9')v+=(unsigned)(h-'0');
                    else if(h>='a'&&h<='f')v+=(unsigned)(h-'a'+10);
                    else if(h>='A'&&h<='F')v+=(unsigned)(h-'A'+10);
                    else ok=0;}
                if(ok){p+=4;c=v<128?(unsigned char)v:(unsigned char)'?';}
                else c='?';
            } else c=(unsigned char)e;
        }
        if(o+1>=n)return SPOT32_ERR_BUFFER;
        out[o++]=(char)c;
    }
    if(*p!='"')return SPOT32_ERR_PARSE;
    out[o]=0;return SPOT32_OK;
}
int spot32_json_long(const char *json,const char *key,long *out){
    if(!json||!key||!out)return SPOT32_ERR_ARGUMENT;
    const char *p=find_key(json,key);if(!p)return SPOT32_ERR_NOT_FOUND;
    char *end;long v=strtol(p,&end,10);if(end==p)return SPOT32_ERR_PARSE;
    *out=v;return SPOT32_OK;
}
int spot32_json_bool(const char *json,const char *key,int *out){
    if(!json||!key||!out)return SPOT32_ERR_ARGUMENT;
    const char *p=find_key(json,key);if(!p)return SPOT32_ERR_NOT_FOUND;
    if(!strncmp(p,"true",4)){*out=1;return SPOT32_OK;}
    if(!strncmp(p,"false",5)){*out=0;return SPOT32_OK;}
    return SPOT32_ERR_PARSE;
}
int spot32_parse_now_playing(const char *json,spot32_now_playing *np){
    if(!json||!np)return SPOT32_ERR_ARGUMENT;
    memset(np,0,sizeof*np);
    /* item.name is the first "name" after "item"; fall back to first name. */
    const char *item=strstr(json,"\"item\"");
    const char *scope=item?item:json;
    if(spot32_json_string(scope,"name",np->track,sizeof np->track))return SPOT32_ERR_PARSE;
    const char *art=strstr(scope,"\"artists\"");
    if(art)spot32_json_string(art,"name",np->artist,sizeof np->artist);
    const char *alb=strstr(scope,"\"album\"");
    if(alb)spot32_json_string(alb,"name",np->album,sizeof np->album);
    const char *dev=strstr(json,"\"device\"");
    if(dev)spot32_json_string(dev,"name",np->device,sizeof np->device);
    spot32_json_long(json,"progress_ms",&np->progress_ms);
    spot32_json_long(scope,"duration_ms",&np->duration_ms);
    spot32_json_bool(json,"is_playing",&np->is_playing);
    return SPOT32_OK;
}
