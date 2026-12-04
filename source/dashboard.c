/* Resolution-aware NS2xUSBDirect dashboard. SPDX-License-Identifier: ISC */
#ifdef __SWITCH__
#include <switch.h>
#endif
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dashboard.h"
#include "version.h"
#include "../assets/glass-font.h"

#define CANVAS_W 1280.f
#define CANVAS_H 720.f
#define TEXT_MAX 8192
#define WHITE 0xf3f8ff
#define MUTED 0xa6bed5
#define CYAN 0x7af3ee

extern const unsigned char glass_font_start[], glass_font_end[];
static EGLDisplay display = EGL_NO_DISPLAY;
static EGLSurface surface = EGL_NO_SURFACE;
static EGLContext context = EGL_NO_CONTEXT;
static GLuint shapes, letters, texture, vao, vbo;
static GLint rect_uv, color_uv, radius_uv, kind_uv, time_uv;
static EGLint width, height;
static float phase;
#ifdef __SWITCH__
static NWindow *window;
static uint32_t previous_w, previous_h;
static bool window_changed, use_mode_dimensions;
#endif

typedef struct { float x,y,u,v,r,g,b; } vertex_t;
static vertex_t vertices[TEXT_MAX];
static size_t count;

static const char shape_vs[] =
    "#version 300 es\n"
    "uniform vec4 box; uniform int kind; out vec2 p;"
    "void main(){ vec2 q=vec2((gl_VertexID==1||gl_VertexID==3)?1.:0.,gl_VertexID>=2?1.:0.);"
    "p=box.xy+q*box.zw+(kind==0?vec2(0.):(q*2.-1.)*1.6);gl_Position=vec4(p.x/640.-1.,1.-p.y/360.,0.,1.);}";
static const char shape_fs[] =
    "#version 300 es\nprecision highp float; in vec2 p;out vec4 outColor;"
    "uniform vec4 box;uniform vec4 tint; uniform float radius,phase; uniform int kind;"
    "vec3 sky(vec2 a){"
    "vec2 q=a/vec2(1280.,720.);"
    "vec2 v=(q-vec2(.13+.05*sin(phase),.19+.03*cos(phase)))*vec2(1.05,1.26);"
    "vec2 m=(q-vec2(.94,.38+.065*sin(phase+.7)))*vec2(1.45,1.12);"
    "float g=exp(-6.*dot(v,v)),h=exp(-5.*dot(m,m));"
    "float ribbon=exp(-22.*abs(q.y-.63+.23*sin(q.x*3.1+.65)));"
    "float ribbon2=exp(-19.*abs(q.y-.57+.25*sin(q.x*3.1+.56)));"
    "return vec3(.025,.046,.09)+g*vec3(.01,.21,.23)+h*vec3(.16,.095,.34)"
    "+ribbon*vec3(.013,.032,.06)+ribbon2*vec3(.01,.025,.048);}"
    "void main(){"
    "if(kind==0){outColor=vec4(sky(p),1.);return;}"
    "vec2 uv=clamp((p-box.xy)/box.zw,0.,1.);"
    "vec2 q=abs(p-box.xy-box.zw*.5) - box.zw*.5+radius;"
    "float dist=length(max(q,0.))+min(max(q.x,q.y),0.)-radius;"
    "float aa=max(fwidth(dist)*.7,.12);"
    "float alpha=1.-smoothstep(-aa,aa,dist);"
    "if(kind==2){outColor=vec4(tint.rgb,tint.a*alpha);return;}"
    "float rim=exp(-max(0.,-dist)*.47);"
    "float bevel=exp(-max(0.,-dist)*.16);"
    "vec2 bend=(uv-.5)*vec2(125.,90.)*bevel;"
    "vec3 c=mix(sky(p+bend),tint.rgb,tint.a);"
    "c+=vec3(.32,.44,.53)*rim*(.25+.75*pow(1.-uv.y,3.));"
    "c+=vec3(.038,.061,.084)*(1.-uv.y)+"
    "   vec3(.023,.055,.064)*exp(-17.*uv.y)*(1.-uv.x);"
    "outColor=vec4(c,alpha);}";
static const char text_vs[] =
    "#version 300 es\n"
    "layout(location=0) in vec2 p;layout(location=1) in vec2 t;layout(location=2) in vec3 c;"
    "out vec2 uv;out vec3 rgb;"
    "void main(){uv=t;rgb=c;gl_Position=vec4(p.x/640.-1.,1.-p.y/360.,0.,1.);}";
static const char text_fs[] =
    "#version 300 es\nprecision highp float;"
    "uniform sampler2D atlas;in vec2 uv;in vec3 rgb;out vec4 outColor;"
    "void main(){float d=texture(atlas,uv).r;float w=max(.006,.62*fwidth(d));"
    "outColor=vec4(rgb,smoothstep(.502-w,.502+w,d));}";

static GLuint shader(GLenum kind, const char *src)
{
    GLuint id=glCreateShader(kind);
    if (!id) return 0;
    glShaderSource(id,1,&src,NULL);
    glCompileShader(id);
    GLint ok=0;
    glGetShaderiv(id,GL_COMPILE_STATUS,&ok);
    if (ok) return id;
#ifndef __SWITCH__
    char log[1024]; glGetShaderInfoLog(id,sizeof(log),NULL,log); fprintf(stderr,"%s\n",log);
#endif
    glDeleteShader(id);
    return 0;
}

static GLuint program(const char *v, const char *f)
{
    GLuint a=shader(GL_VERTEX_SHADER,v), b=shader(GL_FRAGMENT_SHADER,f), id=0;
    if (a && b && (id=glCreateProgram())) {
        glAttachShader(id,a);
        glAttachShader(id,b);
        glLinkProgram(id);
        GLint ok=0;
        glGetProgramiv(id,GL_LINK_STATUS,&ok);
        if (!ok) { glDeleteProgram(id); id=0; }
    }
    if (a) glDeleteShader(a);
    if (b) glDeleteShader(b);
    return id;
}

static bool load_texture(void)
{
    size_t n=(size_t)FONT_W*FONT_H, made=0;
    const unsigned char *src=glass_font_start, *end=glass_font_end;
    unsigned char *base=malloc(n);
    if (!base) return false;
    while(src<end && made<n) {
        unsigned cmd=*src++, sz=(cmd&127)+1;
        if (sz>n-made || (size_t)(end-src)<(cmd&128?1u:sz)) break;
        if (cmd&128) memset(base+made,*src++,sz);
        else { memcpy(base+made,src,sz); src+=sz; }
        made+=sz;
    }
    if (made==n && src==end) {
        glGenTextures(1,&texture);
        glBindTexture(GL_TEXTURE_2D,texture);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
        glPixelStorei(GL_UNPACK_ALIGNMENT,1);
        glTexImage2D(GL_TEXTURE_2D,0,GL_R8,FONT_W,FONT_H,0,GL_RED,GL_UNSIGNED_BYTE,base);
    }
    free(base);
    return texture && glGetError()==GL_NO_ERROR;
}

static void close_egl(void)
{
    if (display!=EGL_NO_DISPLAY) {
        if (eglGetCurrentContext()==context && context!=EGL_NO_CONTEXT) {
            glDeleteBuffers(1,&vbo); glDeleteVertexArrays(1,&vao);
            glDeleteTextures(1,&texture); glDeleteProgram(shapes); glDeleteProgram(letters);
        }
        eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
        if (context!=EGL_NO_CONTEXT) eglDestroyContext(display,context);
        if (surface!=EGL_NO_SURFACE) eglDestroySurface(display,surface);
        eglTerminate(display);
    }
    vbo=vao=texture=shapes=letters=0;
    display=EGL_NO_DISPLAY; surface=EGL_NO_SURFACE; context=EGL_NO_CONTEXT;
}

void dashboard_close(void)
{
    close_egl();
#ifdef __SWITCH__
    if (window_changed) (void)nwindowSetDimensions(window,previous_w,previous_h);
    window_changed=use_mode_dimensions=false;
#endif
}

static bool open_egl(int preview_w, int preview_h)
{
    EGLConfig cfg; EGLint n=0;
    const EGLint attr[]={EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,
#ifndef __SWITCH__
        EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,
#endif
        EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_NONE};
    const EGLint ctxattr[]={EGL_CONTEXT_MAJOR_VERSION,3,EGL_NONE};
    display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display==EGL_NO_DISPLAY || !eglInitialize(display,NULL,NULL) ||
        !eglBindAPI(EGL_OPENGL_ES_API) || !eglChooseConfig(display,attr,&cfg,1,&n) || !n) goto fail;
#ifdef __SWITCH__
    (void)preview_w; (void)preview_h;
    surface=eglCreateWindowSurface(display,cfg,window,NULL);
#else
    const EGLint pbuf[]={EGL_WIDTH,preview_w,EGL_HEIGHT,preview_h,EGL_NONE};
    surface=eglCreatePbufferSurface(display,cfg,pbuf);
#endif
    context=eglCreateContext(display,cfg,EGL_NO_CONTEXT,ctxattr);
    if (surface==EGL_NO_SURFACE || context==EGL_NO_CONTEXT ||
        !eglMakeCurrent(display,surface,surface,context)) goto fail;
    shapes=program(shape_vs,shape_fs);
    letters=program(text_vs,text_fs);
    if (!shapes || !letters || !load_texture()) goto fail;
    rect_uv=glGetUniformLocation(shapes,"box");
    color_uv=glGetUniformLocation(shapes,"tint");
    radius_uv=glGetUniformLocation(shapes,"radius");
    kind_uv=glGetUniformLocation(shapes,"kind");
    time_uv=glGetUniformLocation(shapes,"phase");
    glUseProgram(letters);
    glUniform1i(glGetUniformLocation(letters,"atlas"),0);
    glGenVertexArrays(1,&vao); glBindVertexArray(vao);
    glGenBuffers(1,&vbo); glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(vertex_t),(void*)offsetof(vertex_t,x));
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,sizeof(vertex_t),(void*)offsetof(vertex_t,u));
    glVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE,sizeof(vertex_t),(void*)offsetof(vertex_t,r));
    for (GLuint i=0;i<3;i++) glEnableVertexAttribArray(i);
    if (!vao || !vbo || glGetError()!=GL_NO_ERROR) goto fail;
    return true;
fail:
    close_egl();
    return false;
}

bool dashboard_open(void)
{
#ifdef __SWITCH__
    window=nwindowGetDefault();
    if (R_SUCCEEDED(nwindowGetDimensions(window,&previous_w,&previous_h)) &&
        previous_w && previous_h &&
        R_SUCCEEDED(nwindowSetModeDimensions(window,0,0,0,0))) {
        window_changed=true;
        use_mode_dimensions=true;
        if (open_egl(0,0)) return true;
        dashboard_close();
    }
    return open_egl(0,0);
#else
    return open_egl(1920,1080);
#endif
}

#ifndef __SWITCH__
bool dashboard_preview_open(int w,int h) { return open_egl(w,h); }
#endif

static float red(unsigned c) { return ((c>>16)&255)/255.f; }
static float green(unsigned c) { return ((c>>8)&255)/255.f; }
static float blue(unsigned c) { return (c&255)/255.f; }

static void shape(int kind,float x,float y,float w,float h,float r,unsigned c,float a)
{
    if (w<=0 || h<=0) return;
    glUniform4f(rect_uv,x,y,w,h);
    glUniform4f(color_uv,red(c),green(c),blue(c),a);
    glUniform1f(radius_uv,fminf(r,0.5f*fminf(w,h)));
    glUniform1i(kind_uv,kind);
    glDrawArrays(GL_TRIANGLE_STRIP,0,4);
}

static void glass(float x,float y,float w,float h,float r)
{
    shape(2,x+1,y+5,w,h,r,0x020811,.35f);
    shape(1,x,y,w,h,r,0x101b2c,.53f);
}

static unsigned next_cp(const unsigned char **p)
{
    const unsigned char *s=*p;
    unsigned n=*s++;
    if (n>=0xc2 && n<=0xdf && (*s&0xc0)==0x80) n=((n&31)<<6)|(*s++&63);
    else if (n>=128) {
        while ((*s&0xc0)==0x80) ++s;
        n='?';
    }
    *p=s;
    return n;
}

static const glyph_t *glyph(unsigned cp)
{
    if (cp>=32 && cp<=126) return &font_glyph[cp-32];
    if (cp>=160 && cp<=255 && cp!=173) return &font_glyph[95+cp-160];
    if (cp==0x2026) return &font_glyph[191];
    return &font_glyph['?'-32];
}

static void emit(const glyph_t *g,float x,float y,float scale,unsigned c)
{
    if (!g->w || count+6>TEXT_MAX) return;
    float l=x+g->dx*scale,t=y+g->dy*scale,r=l+g->w*scale,b=t+g->h*scale;
    float u0=(float)g->x/FONT_W, v0=(float)g->y/FONT_H;
    float u1=(float)(g->x+g->w)/FONT_W, v1=(float)(g->y+g->h)/FONT_H;
    vertex_t a={l,t,u0,v0,red(c),green(c),blue(c)}, d={r,b,u1,v1,a.r,a.g,a.b};
    vertex_t e={r,t,u1,v0,a.r,a.g,a.b}, f={l,b,u0,v1,a.r,a.g,a.b};
    vertices[count++]=a; vertices[count++]=e; vertices[count++]=d;
    vertices[count++]=a; vertices[count++]=d; vertices[count++]=f;
}

/* Clamp by real glyph advances so long filenames cannot overlap adjacent cards. */
static void text(float x,float y,float size,float limit,unsigned c,const char *label)
{
    float s=size/FONT_EM, total=0;
    const unsigned char *p=(const unsigned char*)label;
    while (*p) total+=glyph(next_cp(&p))->advance*s/64.f;
    float edge=x+limit;
    const glyph_t *ellipsis=glyph(0x2026);
    float reserve=total>limit?ellipsis->advance*s/64.f:0.f;
    for (p=(const unsigned char*)label;*p;) {
        const glyph_t *g=glyph(next_cp(&p));
        float a=g->advance*s/64.f;
        if (x+a+reserve>edge+.01f) { emit(ellipsis,x,y,s,c); break; }
        emit(g,x,y,s,c); x+=a;
    }
}

static void format_bytes(uint64_t bytes,char *out,size_t cap)
{
    const char *units[]={"B","KiB","MiB","GiB","TiB","PiB","EiB"};
    double value=(double)bytes;
    size_t n=0;
    for (;value>=1024. && n+1<sizeof(units)/sizeof(*units);++n) value/=1024.;
    snprintf(out,cap,n?"%.1f %s":"%.0f %s",value,units[n]);
}

static void control(float x,float w,const char *key,const char *caption)
{
    glass(x,610,w,57,20);
    shape(2,x+12,621,35,35,12,0x9deaf5,.22f);
    text(x+23,646,19,24,WHITE,key);
    text(x+59,646,20,w-70,WHITE,caption);
}

static bool dimensions(void)
{
    return eglQuerySurface(display,surface,EGL_WIDTH,&width) &&
           eglQuerySurface(display,surface,EGL_HEIGHT,&height) && width>0 && height>0;
}

bool dashboard_blank(void)
{
    glDisable(GL_SCISSOR_TEST);
    glClearColor(0,0,0,1);
    glClear(GL_COLOR_BUFFER_BIT);
    return eglSwapBuffers(display,surface)==EGL_TRUE;
}

static bool render_dashboard(const app_status_t *st,bool valid,uint64_t freeb,uint64_t total,bool activity)
{
    if (!dimensions()) return false;
#ifdef __SWITCH__
    /* EGL may keep its old buffers when a new TV resolution is selected. */
    uint32_t want_w=0,want_h=0;
    if (use_mode_dimensions && R_SUCCEEDED(nwindowGetDimensions(window,&want_w,&want_h)) &&
        want_w && want_h && (want_w!=(uint32_t)width || want_h!=(uint32_t)height)) {
        close_egl();
        if (!open_egl(0,0) || !dimensions() ||
            want_w!=(uint32_t)width || want_h!=(uint32_t)height) {
            dashboard_close();
            if (!open_egl(0,0) || !dimensions()) return false;
        }
    }
#endif
    uint64_t now=status_now_ms();
    phase=(float)(now%48000)*(6.2831853f/48000.f);
    glViewport(0,0,width,height);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glBindVertexArray(vao);
    glUseProgram(shapes);
    glUniform1f(time_uv,phase);
    shape(0,0,0,CANVAS_W,CANVAS_H,0,0,1);
    count=0;

    static const char *const states[]={"Starting","No cable","Connected","Ready","Transferring","USB error"};
    unsigned idx=(unsigned)st->state;
    if (idx>=sizeof(states)/sizeof(*states)) idx=ST_ERROR;
    unsigned status=idx==ST_ERROR?0xffa4af:idx<=ST_WAITING_CABLE?0xffdb99:CYAN;

    glass(64,46,62,62,19);
    shape(2,82,65,26,17,5,CYAN,.93f);
    shape(2,86,69,18,8,2,0x1b3750,1);
    shape(2,92,81,6,14,2,CYAN,.93f);
    text(147,85,40,790,WHITE,"NS2xUSBDirect");
    text(149,113,17,680,MUTED,"USB file transfer  /  Nintendo Switch 2");
    glass(978,57,238,47,24);
    shape(2,997,73,14,14,7,status,1);
    text(1024,88,21,166,status,states[idx]);

    glass(64,156,738,416,30);
    glass(828,156,388,190,30);
    glass(828,364,388,208,30);
    char value[96], f[40], t[40];
    text(94,206,18,660,CYAN,idx==ST_TRANSFER?"LIVE TRANSFER":"TRANSFER CENTER");
    if (idx==ST_TRANSFER) {
        const char *dir=st->dir==DIR_TO_PC?"Switch to computer":st->dir==DIR_TO_SWITCH?"Computer to Switch":"Copying on SD card";
        text(94,260,44,679,WHITE,dir);
        text(95,308,22,665,MUTED,st->name);
        bool known=st->total>0 && st->total!=UINT64_MAX;
        float fraction=known?(float)fmin(1.,(double)st->done/st->total):0;
        shape(2,94,347,674,16,8,0x9ab8e2,.22f);
        if (known) shape(2,94,347,674*fraction,16,8,CYAN,.95f);
        if (!known) shape(2,94+550*(.5f+.5f*sinf(phase*12.f)),347,108,16,8,CYAN,.74f);
        format_bytes(st->done,f,sizeof(f));
        format_bytes(st->total,t,sizeof(t));
        if (known) snprintf(value,sizeof(value),"%s / %s",f,t);
        else snprintf(value,sizeof(value),"%s transferred",f);
        text(94,407,27,496,WHITE,value);
        if (known) {
            snprintf(value,sizeof(value),"%.0f%%",100*fraction);
            text(687,407,26,85,CYAN,value);
        }
        double elapsed=now>st->start_ms?(now-st->start_ms)/1000.:0.;
        double rate=elapsed>0?st->done/1048576./elapsed:0.;
        snprintf(value,sizeof(value),"%.1f MiB/s average",rate);
        text(94,459,22,665,CYAN,value);
        text(94,530,18,660,MUTED,"Press A to turn off the screen without stopping the copy.");
    } else if (idx==ST_ERROR) {
        text(94,266,40,674,WHITE,"Could not start USB");
        char line[97];
        const char *p=st->error;
        for (int i=0;i<4 && *p;++i) {
            size_t n=strnlen(p,56), cut=n;
            if (n==56 && p[n]) while (cut>29 && p[cut]!=' ') --cut;
            if (cut<=29) cut=n;
            memcpy(line,p,cut); line[cut]=0;
            text(94,320+i*38,21,666,i==0?status:MUTED,line);
            p+=cut;
            while (*p==' ') ++p;
        }
    } else if (activity) {
        text(94,260,39,670,WHITE,"Recent activity");
        unsigned lines=st->log_head<5?st->log_head:5;
        if (!lines) text(94,317,22,665,MUTED,"Transfer events will appear here.");
        for(unsigned i=0;i<lines;i++) {
            shape(2,96,301+46*i,7,7,4,i?MUTED:CYAN,1);
            text(119,315+46*i,20,636,i?MUTED:WHITE,st->log[(st->log_head-1-i)%STATUS_LOG_LINES]);
        }
    } else {
        const char *title=idx==ST_WAITING_CABLE?"Connect your Switch":idx==ST_STARTING?"Getting USB ready":"Ready to move files";
        text(94,262,42,676,WHITE,title);
        text(96,312,21,658,MUTED,"Copy files directly between your computer and the SD card.");
        const char *steps[]={"Plug a data cable into the bottom USB-C port.",
            "Open Nintendo Switch 2 in your computer's file manager.",
            "Drag files in or out, and keep this app open."};
        for(unsigned i=0;i<3;i++) {
            char number[2]={(char)('1'+i),0};
            float y=342+60*i;
            shape(2,94,y,34,34,12,0x92e4f3,.17f);
            text(106,y+24,16,19,CYAN,number);
            text(144,y+25,20,625,WHITE,steps[i]);
        }
    }

    text(858,202,18,330,CYAN,"USB CONNECTION");
    text(858,251,29,334,WHITE,st->usb_speed_mps>=1024?"SuperSpeed":
         st->usb_speed_mps>=512?"High-Speed":st->usb_speed_mps?"Full-Speed":"Waiting for host");
    snprintf(value,sizeof(value),"%u sent  /  %u received",st->files_to_pc,st->files_to_switch);
    text(858,300,18,326,MUTED,value);
    text(858,410,18,330,CYAN,"SD CARD");
    if(valid) {
        format_bytes(freeb,f,sizeof(f)); format_bytes(total,t,sizeof(t));
        snprintf(value,sizeof(value),"%s free",f);
        text(858,458,29,334,WHITE,value);
        snprintf(value,sizeof(value),"%s total capacity",t);
        text(858,496,18,334,MUTED,value);
        shape(2,858,523,326,10,5,0xa0bddb,.21f);
        if (total && freeb<=total)
            shape(2,858,523,326*(1.f-(float)((double)freeb/total)),10,5,0x8db7ff,.9f);
    } else {
        text(858,458,27,334,WHITE,"Capacity unavailable");
    }

    control(64,251,"A","Screen off / wake");
    control(333,179,"X",activity?"Guide":"Activity");
    control(529,161,"+","Safe exit");
    snprintf(value,sizeof(value),"%dx%d   /   v%s",width,height,APP_VERSION);
    text(943,647,19,277,MUTED,value);
    glUseProgram(letters);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D,texture);
    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,count*sizeof(*vertices),vertices,GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES,0,(GLsizei)count);
    return glGetError()==GL_NO_ERROR && eglSwapBuffers(display,surface)==EGL_TRUE;
}


bool dashboard_draw(const app_status_t *st,bool valid,uint64_t freeb,uint64_t total,bool activity)
{
    if (render_dashboard(st,valid,freeb,total,activity)) return true;
#ifdef __SWITCH__
    /* A high-resolution window may allocate successfully but fail to present.
     * Try the original size once before main falls back to the console. */
    if (use_mode_dimensions) {
        dashboard_close();
        return open_egl(0,0) && render_dashboard(st,valid,freeb,total,activity);
    }
#endif
    return false;
}
