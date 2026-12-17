#include "touch_hud_text.h"
#include <GLES2/gl2.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
static GLuint prog=0; static GLint aPos=-1,aCol=-1;
static int dzIdx=1, radIdx=1; /* defaults 0.16 / 19% */
static const float DZ_VALS[3]={0.10f,0.16f,0.25f};
static const float RAD_VALS[3]={0.15f,0.19f,0.24f};
static GLuint compile(GLenum t,const char*s){
    GLuint sh=glCreateShader(t); glShaderSource(sh,1,&s,0); glCompileShader(sh); return sh;
}
void TouchHud_InitGLES(void){
    const char *vs="attribute vec2 aPos;attribute vec4 aCol;varying vec4 vCol;"
        "void main(){vCol=aCol;gl_Position=vec4(aPos,0.0,1.0);}";
    const char *fs="precision mediump float;varying vec4 vCol;"
        "void main(){gl_FragColor=vCol;}";
    prog=glCreateProgram();
    glAttachShader(prog,compile(GL_VERTEX_SHADER,vs));
    glAttachShader(prog,compile(GL_FRAGMENT_SHADER,fs));
    glLinkProgram(prog);
    aPos=glGetAttribLocation(prog,"aPos"); aCol=glGetAttribLocation(prog,"aCol");
}
/* 7-segment patterns: a b c d e f g */
static int seg_pattern(char ch){
    switch(ch){
    case '0':return 0x3F; case '1':return 0x06; case '2':return 0x5B;
    case '3':return 0x4F; case '4':return 0x66; case '5':return 0x6D;
    case '6':return 0x7D; case '7':return 0x07; case '8':return 0x7F;
    case '9':return 0x6F; case 'A':return 0x77; case 'D':return 0x5E;
    case 'F':return 0x71; case 'L':return 0x38; case 'N':return 0x54;
    case 'O':return 0x3F; case 'P':return 0x73; case 'R':return 0x50;
    case 'S':return 0x6D; case 'T':return 0x78; case 'Z':return 0x5B;
    case '-':return 0x40; default:return 0;
    }
}
static float W,H;
static float buf[8192*6]; static int bn;
static void emit(float x,float y,float r,float g,float b){
    if(bn>=(int)(sizeof(buf)/sizeof(float))-6) return;
    buf[bn++]=x/W*2-1; buf[bn++]=1-y/H*2;
    buf[bn++]=r;buf[bn++]=g;buf[bn++]=b;buf[bn++]=0.95f;
}
static void seg_line(float x1,float y1,float x2,float y2,float r,float g,float b){
    emit(x1,y1,r,g,b); emit(x2,y2,r,g,b);
}
static void draw_char(char ch,float x,float y,float w,float h,float r,float g,float b){
    if(ch=='.'){ seg_line(x+w*0.4f,y+h,x+w*0.6f,y+h,r,g,b); return; }
    if(ch==':'){ seg_line(x+w*0.5f,y+h*0.3f,x+w*0.5f,y+h*0.35f,r,g,b);
                 seg_line(x+w*0.5f,y+h*0.65f,x+w*0.5f,y+h*0.7f,r,g,b); return; }
    int p=seg_pattern(ch); float m=h/2;
    if(p&0x01)seg_line(x,y,x+w,y,r,g,b);          /* a */
    if(p&0x02)seg_line(x+w,y,x+w,y+m,r,g,b);      /* b */
    if(p&0x04)seg_line(x+w,y+m,x+w,y+h,r,g,b);    /* c */
    if(p&0x08)seg_line(x,y+h,x+w,y+h,r,g,b);      /* d */
    if(p&0x10)seg_line(x,y+m,x,y+h,r,g,b);        /* e */
    if(p&0x20)seg_line(x,y,x,y+m,r,g,b);          /* f */
    if(p&0x40)seg_line(x,y+m,x+w,y+m,r,g,b);      /* g */
}
static void draw_text(const char*s,float x,float y,float scale,float r,float g,float b){
    float cw=11*scale, chh=18*scale;
    for(int i=0;s[i];i++) draw_char(s[i],x+i*(cw+4*scale),y,cw,chh,r,g,b);
}
static void pill(float x,float y,float w,float h,int on){
    float r=on?0.13f:0.35f,g=on?0.83f:0.35f,b=on?0.93f:0.45f;
    seg_line(x,y,x+w,y,r,g,b); seg_line(x+w,y,x+w,y+h,r,g,b);
    seg_line(x+w,y+h,x,y+h,r,g,b); seg_line(x,y+h,x,y,r,g,b);
}
static void pill_rect(int i,int width,int height,float*x,float*y,float*w,float*h){
    *w=width*0.16f; *h=height*0.09f; *y=height*0.02f;
    *x=width*0.02f+i*(*w+width*0.015f);
}
int TouchHud_HandleSettingsTap(DualTouchController *ctrl,float x,float y,int width,int height){
    for(int i=0;i<3;i++){ float px,py,pw,ph; pill_rect(i,width,height,&px,&py,&pw,&ph);
        if(x>=px&&x<=px+pw&&y>=py&&y<=py+ph){
            if(i==0) ctrl->floatingOrigin=!ctrl->floatingOrigin;
            if(i==1){ dzIdx=(dzIdx+1)%3; ctrl->deadzone=DZ_VALS[dzIdx]; }
            if(i==2){ radIdx=(radIdx+1)%3; ctrl->maxRadiusPx=RAD_VALS[radIdx]*height; }
            return 1;
        } }
    return 0;
}
void TouchHud_RenderGLES(const DualTouchController *ctrl,float fps,int width,int height){
    if(!prog) return;
    W=(float)width; H=(float)height; bn=0;
    char line[96];
    snprintf(line,sizeof(line),"FPS %.0f L %03u %03u R %03u %03u",
        fps,ctrl->left.rawX,ctrl->left.rawY,ctrl->right.rawX,ctrl->right.rawY);
    draw_text(line,width*0.02f,height*0.14f,1.0f,0.65f,0.95f,1.0f);
    const char *labels[3];
    char dz[24],rad[24];
    snprintf(dz,sizeof(dz),"DZ %.2f",ctrl->deadzone);
    snprintf(rad,sizeof(rad),"RAD %.0f",100.0f*ctrl->maxRadiusPx/height);
    labels[0]=ctrl->floatingOrigin?"FLOAT ON":"FLOAT OFF";
    labels[1]=dz; labels[2]=rad;
    for(int i=0;i<3;i++){ float px,py,pw,ph; pill_rect(i,width,height,&px,&py,&pw,&ph);
        pill(px,py,pw,ph,i==0?ctrl->floatingOrigin:1);
        draw_text(labels[i],px+8,py+ph*0.28f,0.8f,1,1,1);
    }
    glUseProgram(prog); glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(2.0f);
    glEnableVertexAttribArray(aPos); glEnableVertexAttribArray(aCol);
    glVertexAttribPointer(aPos,2,GL_FLOAT,GL_FALSE,6*sizeof(float),buf);
    glVertexAttribPointer(aCol,4,GL_FLOAT,GL_FALSE,6*sizeof(float),buf+2);
    glDrawArrays(GL_LINES,0,bn/6);
    glDisableVertexAttribArray(aPos); glDisableVertexAttribArray(aCol);
    glEnable(GL_DEPTH_TEST); glDisable(GL_BLEND);
}
