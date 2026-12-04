/* Offscreen smoke test for the production shaders. SPDX-License-Identifier: ISC */
#include <GLES3/gl3.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dashboard.h"

bool dashboard_preview_open(int w,int h);
uint64_t status_now_ms(void) { return 15800; }

int main(int argc,char **argv)
{
    if (argc!=4) return 2;
    int w=atoi(argv[1]),h=w*9/16;
    if (w!=1280 && w!=1920 && w!=3840) return 2;
    if (!dashboard_preview_open(w,h)) return 3;
    app_status_t s={.state=ST_TRANSFER,.dir=DIR_TO_SWITCH,.usb_speed_mps=1024,
        .start_ms=1200,.done=1800ull<<20,.total=4400ull<<20,.files_to_switch=12,.files_to_pc=3};
    snprintf(s.name,sizeof(s.name),"SwitchNest Archive - Décembre 2026.zip");
    int scenario=atoi(argv[2]);
    if (scenario==1) s.state=ST_WAITING_CABLE;
    if (scenario==2) {
        s.state=ST_ERROR;
        snprintf(s.error,sizeof(s.error),"USB setup failed while opening the transfer interface: error 2345-6789. Unplug the cable and reopen the dashboard.");
    }
    if (scenario==3) {
        s.state=ST_SESSION; s.log_head=2;
        snprintf(s.log[0],sizeof(s.log[0]),"Received SwitchNest Archive.zip");
        snprintf(s.log[1],sizeof(s.log[1]),"Sent Backup.zip");
    }
    if (!dashboard_draw(&s,true,299ull<<30,512ull<<30,scenario==3)) return 4;
    unsigned char *pixels=malloc((size_t)w*h*4);
    if (!pixels) return 5;
    glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
    if (glGetError()!=GL_NO_ERROR) return 6;
    unsigned near_white=0;
    for (size_t i=0;i<(size_t)w*h*4;i+=4)
        if (pixels[i]>225 && pixels[i+1]>230 && pixels[i+2]>235) ++near_white;
    if (near_white<1000) return 7;
    FILE *f=fopen(argv[3],"wb");
    if (!f) return 8;
    fprintf(f,"P6\n%d %d\n255\n",w,h);
    for(int y=h-1;y>=0;y--) for(int x=0;x<w;x++)
        fwrite(pixels+((size_t)y*w+x)*4,1,3,f);
    if (fclose(f)) return 8;
    if (!dashboard_blank()) return 9;
    glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
    if (glGetError()!=GL_NO_ERROR) return 10;
    for (size_t i=0;i<(size_t)w*h*4;i+=4)
        if (pixels[i] || pixels[i+1] || pixels[i+2]) return 11;
    if (!dashboard_draw(&s,true,299ull<<30,512ull<<30,scenario==3)) return 12;
    free(pixels);
    dashboard_close();
    printf("%dx%d dashboard scenario %d PASS, including blank + redraw\n",w,h,scenario);
    return 0;
}
