#include "libspot32/config/config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void spot32_config_defaults(spot32_config *c){
    if(!c)return;
    memset(c,0,sizeof*c);
    snprintf(c->redirect_uri,sizeof c->redirect_uri,"http://127.0.0.1:8888/callback");
    snprintf(c->market,sizeof c->market,"CZ");c->volume=50;
}
static void trim(char *s){size_t n=strlen(s);
    while(n&&(s[n-1]==' '||s[n-1]=='\t'||s[n-1]=='\r'||s[n-1]=='\n'||s[n-1]=='"'||s[n-1]==','))s[--n]=0;
    while(*s==' '||*s=='\t'||*s=='"')memmove(s,s+1,strlen(s));}
int spot32_config_parse(const char *text,spot32_config *c){
    if(!text||!c)return SPOT32_ERR_ARGUMENT;
    spot32_config_defaults(c);
    char line[512];const char *p=text;
    while(*p){size_t i=0;while(p[i]&&p[i]!='\n'&&i<sizeof line-1){line[i]=p[i];i++;}
        line[i]=0;p+=i;if(*p=='\n')p++;
        char *s=line;while(*s==' '||*s=='\t')s++;
        if(!*s||*s=='#'||*s==';'||*s=='[')continue;
        char *eq=strchr(s,'=');if(!eq)eq=strchr(s,':');if(!eq)continue;
        *eq=0;char *key=s,*val=eq+1;trim(key);trim(val);
        /* strip SPOT32_ prefix and lowercase key in place */
        if(!strncmp(key,"SPOT32_",7))key+=7;
        for(char *q=key;*q;q++)if(*q>='A'&&*q<='Z')*q=(char)(*q+32);
        if(!strcmp(key,"client_id"))snprintf(c->client_id,sizeof c->client_id,"%s",val);
        else if(!strcmp(key,"redirect_uri"))snprintf(c->redirect_uri,sizeof c->redirect_uri,"%s",val);
        else if(!strcmp(key,"device_id"))snprintf(c->device_id,sizeof c->device_id,"%s",val);
        else if(!strcmp(key,"market"))snprintf(c->market,sizeof c->market,"%s",val);
        else if(!strcmp(key,"volume")){long v=strtol(val,NULL,10);c->volume=v<0?0:(v>100?100:(int)v);}
    }
    return SPOT32_OK;
}
