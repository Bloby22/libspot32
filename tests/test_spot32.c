#include "libspot32/spot32.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
    char buf[2048];
    assert(spot32_url_encode("a b/c?d",buf,sizeof buf)==0);
    assert(!strcmp(buf,"a%20b%2Fc%3Fd"));
    unsigned char digest[32];spot32_sha256((const unsigned char*)"abc",3,digest);
    char hex[65];for(int i=0;i<32;i++)sprintf(hex+i*2,"%02x",digest[i]);
    assert(!strcmp(hex,"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
    /* RFC 7636 appendix B vector */
    assert(spot32_pkce_challenge("dBjftJeZ4CVP-mB92K27uhbUJU1p1r_wW1gFWFOEjXk",buf,sizeof buf)==0);
    assert(!strcmp(buf,"E9Melhoa2OwvFrEMTJguCHaoeK1t8URWbuGJSstw-cM"));
    assert(spot32_auth_url("cid","http://127.0.0.1:8888/callback",buf,"s",buf,sizeof buf)==0);
    assert(strstr(buf,"accounts.spotify.com/authorize"));
    spot32_request r;
    assert(spot32_build_request("search","Reznik Bila",&r)==0);
    assert(strstr(r.url,"q=Reznik%20Bila"));
    assert(spot32_build_request("volume","250",&r)==0);
    assert(strstr(r.url,"volume_percent=100"));
    assert(spot32_build_request("bogus",NULL,&r)!=0);
    const char *json="{\"progress_ms\":65000,\"is_playing\":true,"
        "\"device\":{\"name\":\"PC\"},\"item\":{\"name\":\"Bila Nula\",\"duration_ms\":214000,"
        "\"artists\":[{\"name\":\"Reznik\"}],\"album\":{\"name\":\"Album\"}}}";
    spot32_now_playing np;
    assert(spot32_parse_now_playing(json,&np)==0);
    assert(!strcmp(np.track,"Bila Nula")&&!strcmp(np.artist,"Reznik"));
    assert(np.progress_ms==65000&&np.duration_ms==214000&&np.is_playing==1);
    spot32_config c;
    assert(spot32_config_parse("client_id=abc\nvolume=250\nmarket=SK\n",&c)==0);
    assert(!strcmp(c.client_id,"abc")&&c.volume==100&&!strcmp(c.market,"SK"));
    assert(spot32_progress_bar(50,100,10,buf,sizeof buf)==0);
    assert(!strcmp(buf,"[#####-----]"));
    char screen[1024];
    assert(spot32_render_tui(&np,60,screen,sizeof screen)==0);
    assert(strstr(screen,"Bila Nula"));
    puts("all tests passed");
    return 0;
}
