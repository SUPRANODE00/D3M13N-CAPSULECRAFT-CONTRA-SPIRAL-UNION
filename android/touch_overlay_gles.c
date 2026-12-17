#include "touch_overlay_gles.h"
#include <GLES2/gl2.h>
#include <math.h>
static GLuint prog=0; static GLint aPos=-1,aCol=-1;
static GLuint compile(GLenum type,const char*src){
    GLuint sh=glCreateShader(type); glShaderSource(sh,1,&src,0); glCompileShader(sh); return sh;
}
void TouchOverlay_Init(void){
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
static float W,H;
static void emit(float *buf,int *n,float x,float y,float r,float g,float b,float a){
    buf[(*n)++]=x/W*2-1; buf[(*n)++]=1-y/H*2;
    buf[(*n)++]=r;buf[(*n)++]=g;buf[(*n)++]=b;buf[(*n)++]=a;
}
static void circle(float cx,float cy,float rad,int filled,float r,float g,float b,float a){
    float buf[64*6]; int n=0;
    if(filled) emit(buf,&n,cx,cy,r,g,b,a);
    for(int i=0;i<=48;i++){ float t=(float)i/48*6.2831853f;
        emit(buf,&n,cx+cosf(t)*rad,cy+sinf(t)*rad,r,g,b,a); }
    glVertexAttribPointer(aPos,2,GL_FLOAT,GL_FALSE,6*sizeof(float),buf);
    glVertexAttribPointer(aCol,4,GL_FLOAT,GL_FALSE,6*sizeof(float),buf+2);
    glDrawArrays(filled?GL_TRIANGLE_FAN:GL_LINE_STRIP,0,n/6);
}
void TouchOverlay_Draw(const DualTouchController *c,int width,int height){
    if(!prog) return;
    W=(float)width; H=(float)height;
    glUseProgram(prog);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);
    glEnableVertexAttribArray(aPos); glEnableVertexAttribArray(aCol);
    const VirtualStick *sticks[2]={&c->left,&c->right};
    for(int i=0;i<2;i++){ const VirtualStick *s=sticks[i]; if(!s->active) continue;
        float r=i==0?0.13f:0.85f, g=i==0?0.83f:0.27f, b=0.95f;
        circle(s->anchorX,s->anchorY,c->maxRadiusPx,0,r,g,b,0.9f);
        circle(s->anchorX,s->anchorY,c->maxRadiusPx*c->deadzone,0,0.96f,0.77f,0.26f,0.9f);
        float dx=s->currentX-s->anchorX, dy=s->currentY-s->anchorY;
        float m=sqrtf(dx*dx+dy*dy);
        if(m>c->maxRadiusPx){dx*=c->maxRadiusPx/m;dy*=c->maxRadiusPx/m;}
        circle(s->anchorX+dx,s->anchorY+dy,26,1,r,g,b,0.55f);
    }
    for(int i=0;i<3;i++){ float cx,cy,r; TouchCtrl_ButtonHitbox(c,i,&cx,&cy,&r);
        int held=(c->heldButtons>>i)&1;
        circle(cx,cy,r,held,0.96f,0.77f,0.26f,held?0.7f:0.35f);
        circle(cx,cy,r,0,0.96f,0.77f,0.26f,0.9f);
    }
    glDisableVertexAttribArray(aPos); glDisableVertexAttribArray(aCol);
    glEnable(GL_DEPTH_TEST); glDisable(GL_BLEND);
}
