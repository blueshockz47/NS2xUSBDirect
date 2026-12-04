/* NS2xUSBDirect graphical dashboard. SPDX-License-Identifier: ISC */
#include <switch.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <stdio.h>
#include <ctype.h>
#include "status.h"
#include "dashboard.h"
#include "version.h"
static EGLDisplay d=EGL_NO_DISPLAY;
static EGLSurface s=EGL_NO_SURFACE;
static EGLContext c=EGL_NO_CONTEXT;
static EGLint w,h;
void dashboard_close(void){
 if(d!=EGL_NO_DISPLAY){eglMakeCurrent(d,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
 if(c!=EGL_NO_CONTEXT)eglDestroyContext(d,c);
 if(s!=EGL_NO_SURFACE)eglDestroySurface(d,s);
 eglTerminate(d);}
 d=EGL_NO_DISPLAY;s=EGL_NO_SURFACE;c=EGL_NO_CONTEXT;
}
bool dashboard_open(void){
 EGLConfig cfg; EGLint n;
 const EGLint a[]={EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_NONE};
 const EGLint b[]={EGL_CONTEXT_MAJOR_VERSION,3,EGL_NONE};
 d=eglGetDisplay(EGL_DEFAULT_DISPLAY);
 if(d==EGL_NO_DISPLAY||!eglInitialize(d,NULL,NULL)||!eglBindAPI(EGL_OPENGL_ES_API)||!eglChooseConfig(d,a,&cfg,1,&n)||!n)goto fail;
 s=eglCreateWindowSurface(d,cfg,nwindowGetDefault(),NULL);
 c=eglCreateContext(d,cfg,EGL_NO_CONTEXT,b);
 if(s==EGL_NO_SURFACE||c==EGL_NO_CONTEXT||!eglMakeCurrent(d,s,s,c))goto fail;
 if(!eglQuerySurface(d,s,EGL_WIDTH,&w)||!eglQuerySurface(d,s,EGL_HEIGHT,&h)||w<=0||h<=0)goto fail;
 return true;
 fail: dashboard_close();return false;
}
static void rect(int x,int y,int a,int b,unsigned rgb){
 glScissor(x*w/1280,h-(y+b)*h/720,a*w/1280,b*h/720);
 glClearColor(((rgb>>16)&255)/255.f,((rgb>>8)&255)/255.f,(rgb&255)/255.f,1);
 glClear(GL_COLOR_BUFFER_BIT);
}
/* Original compact 5x7 uppercase bitmap glyphs, row-major. */
static const unsigned char glyph[36][7]={
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,14},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,27,17},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14}};
static void label(int x,int y,int z,unsigned color,const char *p){
 for(;*p&&x+5*z<1240;p++,x+=6*z){
 int k=toupper((unsigned char)*p);const unsigned char *g=k>='A'&&k<='Z'?glyph[k-'A']:k>='0'&&k<='9'?glyph[26+k-'0']:NULL;
 if(g){for(int r=0;r<7;r++)for(int b=0;b<5;b++)if(g[r]&(16>>b))rect(x+b*z,y+r*z,z,z,color);}
 else if(k=='.')rect(x+2*z,y+6*z,z,z,color);
 else if(k=='-')rect(x,y+3*z,5*z,z,color);
 else if(k=='/')for(int r=0;r<5;r++)rect(x+(4-r)*z,y+(r+1)*z,z,z,color);
 else if(k=='+'){rect(x,y+3*z,5*z,z,color);rect(x+2*z,y+z,z,5*z,color);}
 else if(k!=' ') {rect(x,y,5*z,z,color);rect(x+4*z,y,z,4*z,color);rect(x+2*z,y+3*z,3*z,z,color);rect(x+2*z,y+6*z,z,z,color);}
 }}
bool dashboard_blank(void){
 glDisable(GL_SCISSOR_TEST);
 glClearColor(0,0,0,1);
 glClear(GL_COLOR_BUFFER_BIT);
 return eglSwapBuffers(d,s)==EGL_TRUE;
}
bool dashboard_draw(const app_status_t *st,bool valid,uint64_t freeb,uint64_t total,bool activity){
 char t[128];const char *states[]={"STARTING","CONNECT USB DATA CABLE","CONNECTED","READY","TRANSFERRING","ERROR"};
 glEnable(GL_SCISSOR_TEST);rect(0,0,1280,720,0x101722);
 label(48,38,5,0x54cbe8,"NS2XUSBDIRECT");label(48,100,2,0xaab5c5,"USB FILE TRANSFER / " APP_VERSION);
 rect(48,145,1184,125,0x1e293b);
 label(72,165,4,st->state==ST_ERROR?0xff7777:0x65e5a0,states[(unsigned)st->state<6?st->state:5]);
 label(72,215,3,0xffffff,st->usb_speed_mps>=1024?"USB 3 SUPERSPEED":st->usb_speed_mps>=512?"USB 2 HIGH SPEED":"USB LINK");
 rect(48,290,1184,95,0x1e293b);
 if(valid)snprintf(t,sizeof(t),"SD FREE %.1f / %.1f GIB",(double)freeb/1073741824.,(double)total/1073741824.);else snprintf(t,sizeof(t),"SD CAPACITY UNAVAILABLE");
 label(72,310,3,0xffffff,t);
 rect(72,350,1136,12,0x475569);if(valid&&total&&freeb<=total)rect(72,350,(int)(1136*(1.-(double)freeb/total)),12,0x54cbe8);
 rect(48,405,1184,200,0x1e293b);
 if(st->state==ST_TRANSFER){
 label(72,425,3,0x54cbe8,st->dir==DIR_TO_PC?"SWITCH TO PC":st->dir==DIR_TO_SWITCH?"PC TO SWITCH":"SD COPY");
 label(72,460,2,0xffffff,st->name);
 uint64_t now=status_now_ms(),el=now>st->start_ms?now-st->start_ms:0;
 double rate=el?(double)st->done*1000./el/1048576.:0;
 snprintf(t,sizeof(t),"%.1f MIB/S - %.2f GIB",(double)rate,(double)st->done/1073741824.);
 label(72,495,3,0xffffff,t);
 rect(72,550,1136,20,0x475569);
 if(st->total&&st->total!=UINT64_MAX){double f=st->done>=st->total?1.:(double)st->done/st->total;rect(72,550,(int)(1136*f),20,0x54cbe8);}
 }else if(st->state==ST_ERROR){label(72,425,2,0xff7777,st->error);}
 else if(activity&&st->log_head){label(72,425,3,0x54cbe8,"RECENT ACTIVITY");label(72,475,2,0xffffff,st->log[(st->log_head-1)%STATUS_LOG_LINES]);}
 else{label(72,425,3,0x54cbe8,"OPEN YOUR PC FILE MANAGER");label(72,475,2,0xffffff,"DRAG FILES IN OR OUT. KEEP THIS APP OPEN.");}
 label(48,650,3,0xaab5c5,"X ACTIVITY");label(420,650,3,0xaab5c5,"A SCREEN OFF / WAKE");label(980,650,3,0xaab5c5,"+ SAFE EXIT");
 glDisable(GL_SCISSOR_TEST);return eglSwapBuffers(d,s)==EGL_TRUE;
}
