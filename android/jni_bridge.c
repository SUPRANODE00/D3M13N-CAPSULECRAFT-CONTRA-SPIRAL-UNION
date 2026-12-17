/* JNI/GLES2 bridge: avatar on floating island, ethereal matrix/root complex,
   holographic Zenith portal rings, NO vehicles. Repaired/completed from
   Erik's truncated paste (mat4_multiply etc. rewritten clean).
   UNVERIFIED on device until NDK/Termux build.
   Erik Ivan Rivera, DBA D3M13N CAPSULECRAFT. MIT. SIMULATED. */
#include <jni.h>
#include <GLES2/gl2.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "touch_sticks.h"
#include "touch_overlay_gles.h"
#include "touch_hud_text.h"
#include <time.h>

static DualTouchController ctrl;
static int scrW=1280, scrH=720;
static float posX=0,posZ=0,posY=0,velY=0,playerYaw=0,camYaw=0,camPitch=0.35f;
static float sensitivity=1.0f;
static int rimLatched=0;
static JavaVM *gVM=0; static jobject gHapticObj=0; static jmethodID gVibrate=0;

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved){
    (void)reserved; gVM=vm; return JNI_VERSION_1_6;
}
static void call_haptic(int ms){
    if(!gVM||!gHapticObj||!gVibrate) return;
    JNIEnv *env=0; int attached=0;
    /* Render/input thread may not be attached: check, attach if needed. */
    if((*gVM)->GetEnv(gVM,(void**)&env,JNI_VERSION_1_6)!=JNI_OK){
        if((*gVM)->AttachCurrentThread(gVM,&env,0)!=JNI_OK) return;
        attached=1;
    }
    (*env)->CallVoidMethod(env,gHapticObj,gVibrate,(jint)ms);
    if(attached) (*gVM)->DetachCurrentThread(gVM);
}
/* --- mat4 (column-major) --- */
typedef float mat4[16];
static void mat4_identity(mat4 m){ memset(m,0,64); m[0]=m[5]=m[10]=m[15]=1; }
static void mat4_multiply(mat4 out,const mat4 a,const mat4 b){
    mat4 r;
    for(int c=0;c<4;c++) for(int row=0;row<4;row++){
        float s=0; for(int k=0;k<4;k++) s+=a[k*4+row]*b[c*4+k];
        r[c*4+row]=s;
    }
    memcpy(out,r,64);
}
static void mat4_perspective(mat4 m,float fovyDeg,float aspect,float n,float f){
    memset(m,0,64);
    float t=1.0f/tanf(fovyDeg*0.5f*3.14159265f/180.0f);
    m[0]=t/aspect; m[5]=t; m[10]=(f+n)/(n-f); m[11]=-1; m[14]=2*f*n/(n-f);
}
static void mat4_lookAt(mat4 m,float ex,float ey,float ez,float cx,float cy,float cz){
    float fx=cx-ex,fy=cy-ey,fz=cz-ez;
    float fl=sqrtf(fx*fx+fy*fy+fz*fz); fx/=fl;fy/=fl;fz/=fl;
    float rx=-fz,ry=0,rz=fx; /* cross(f, up) simplified for up=+Y... */
    float rl=sqrtf(rx*rx+rz*rz); if(rl<1e-5f){rx=1;rz=0;rl=1;} rx/=rl;rz/=rl;
    float ux=ry*fz-rz*fy, uy=rz*fx-rx*fz, uz=rx*fy-ry*fx;
    mat4_identity(m);
    m[0]=rx;m[4]=ry;m[8]=rz; m[1]=ux;m[5]=uy;m[9]=uz;
    m[2]=-fx;m[6]=-fy;m[10]=-fz;
    m[12]=-(rx*ex+ry*ey+rz*ez); m[13]=-(ux*ex+uy*ey+uz*ez);
    m[14]=fx*ex+fy*ey+fz*ez;
}
static void mat4_translate(mat4 m,float x,float y,float z){
    mat4 t; mat4_identity(t); t[12]=x;t[13]=y;t[14]=z; mat4_multiply(m,m,t);
}
static void mat4_rotateY(mat4 m,float a){
    mat4 r; mat4_identity(r);
    float c=cosf(a),s=sinf(a); r[0]=c;r[8]=s;r[2]=-s;r[10]=c;
    mat4_multiply(m,m,r);
}
static void mat4_scale(mat4 m,float x,float y,float z){
    mat4 s; mat4_identity(s); s[0]=x;s[5]=y;s[10]=z; mat4_multiply(m,m,s);
}
/* --- shaders --- */
static GLuint prog=0; static GLint aPos=-1,aCol=-1,uMVP=-1;
static GLuint compile_shader(GLenum type,const char*src){
    GLuint sh=glCreateShader(type); glShaderSource(sh,1,&src,0);
    glCompileShader(sh); return sh;
}
static void init_gl(void){
    const char *vs="attribute vec3 aPos;attribute vec4 aCol;uniform mat4 uMVP;"
        "varying vec4 vCol;void main(){vCol=aCol;gl_Position=uMVP*vec4(aPos,1.0);}";
    const char *fs="precision mediump float;varying vec4 vCol;"
        "void main(){gl_FragColor=vCol;}";
    prog=glCreateProgram();
    glAttachShader(prog,compile_shader(GL_VERTEX_SHADER,vs));
    glAttachShader(prog,compile_shader(GL_FRAGMENT_SHADER,fs));
    glLinkProgram(prog);
    aPos=glGetAttribLocation(prog,"aPos"); aCol=glGetAttribLocation(prog,"aCol");
    uMVP=glGetUniformLocation(prog,"uMVP");
    TouchOverlay_Init();
    TouchHud_InitGLES();
}
static void draw_verts(GLenum mode,const float*buf,int count,const mat4 mvp){
    glUseProgram(prog); glUniformMatrix4fv(uMVP,1,GL_FALSE,mvp);
    glEnableVertexAttribArray(aPos); glEnableVertexAttribArray(aCol);
    glVertexAttribPointer(aPos,3,GL_FLOAT,GL_FALSE,7*sizeof(float),buf);
    glVertexAttribPointer(aCol,4,GL_FLOAT,GL_FALSE,7*sizeof(float),buf+3);
    glDrawArrays(mode,0,count);
    glDisableVertexAttribArray(aPos); glDisableVertexAttribArray(aCol);
}
static int emit(float*buf,int n,float x,float y,float z,float r,float g,float b,float a){
    buf[n++]=x;buf[n++]=y;buf[n++]=z;buf[n++]=r;buf[n++]=g;buf[n++]=b;buf[n++]=a; return n;
}
static void draw_box(const mat4 vp,float x,float y,float z,float sx,float sy,float sz,
                     float yaw,float r,float g,float b){
    static const float F[6][4][3]={
      {{-.5f,0,.5f},{.5f,0,.5f},{.5f,1,.5f},{-.5f,1,.5f}},
      {{.5f,0,-.5f},{-.5f,0,-.5f},{-.5f,1,-.5f},{.5f,1,-.5f}},
      {{-.5f,0,-.5f},{-.5f,0,.5f},{-.5f,1,.5f},{-.5f,1,-.5f}},
      {{.5f,0,.5f},{.5f,0,-.5f},{.5f,1,-.5f},{.5f,1,.5f}},
      {{-.5f,1,.5f},{.5f,1,.5f},{.5f,1,-.5f},{-.5f,1,-.5f}},
      {{-.5f,0,-.5f},{.5f,0,-.5f},{.5f,0,.5f},{-.5f,0,.5f}}};
    static const int idx[6]={0,1,2,0,2,3};
    float buf[36*7]; int n=0;
    for(int f=0;f<6;f++) for(int i=0;i<6;i++){
        const float*v=F[f][idx[i]];
        n=emit(buf,n,v[0],v[1],v[2],r,g,b,1);
    }
    mat4 model,mvp; mat4_identity(model);
    mat4_translate(model,x,y,z); mat4_rotateY(model,yaw); mat4_scale(model,sx,sy,sz);
    mat4_multiply(mvp,vp,model);
    draw_verts(GL_TRIANGLES,buf,36,mvp);
}
/* --- JNI entry points (com.capsulecraft.TouchStickSurfaceView) --- */
JNIEXPORT void JNICALL
Java_com_capsulecraft_TouchStickSurfaceView_nativeInitGL(JNIEnv*env,jobject thiz){
    if(gHapticObj) (*env)->DeleteGlobalRef(env,gHapticObj);
    gHapticObj=(*env)->NewGlobalRef(env,thiz);
    jclass cls=(*env)->GetObjectClass(env,thiz);
    gVibrate=(*env)->GetMethodID(env,cls,"vibrateHaptic","(I)V");
    TouchCtrl_Init(&ctrl,(float)scrW,(float)scrH);
    init_gl();
}
JNIEXPORT void JNICALL
Java_com_capsulecraft_TouchStickSurfaceView_nativeResize(JNIEnv*env,jobject thiz,jint w,jint h){
    (void)env;(void)thiz; scrW=w; scrH=h;
    glViewport(0,0,w,h); TouchCtrl_Resize(&ctrl,(float)w,(float)h);
}
JNIEXPORT void JNICALL
Java_com_capsulecraft_TouchStickSurfaceView_nativeSetSettings(JNIEnv*env,jobject thiz,
        jfloat deadzone,jfloat curve,jfloat sens,jboolean floating){
    (void)env;(void)thiz;
    ctrl.deadzone=deadzone; ctrl.curve=curve; sensitivity=sens;
    ctrl.floatingOrigin=floating?1:0;
}
JNIEXPORT void JNICALL
Java_com_capsulecraft_TouchStickSurfaceView_nativeOnTouch(JNIEnv*env,jobject thiz,
        jint actionMasked,jint pointerId,jfloat x,jfloat y){
    (void)env;(void)thiz;
    if((actionMasked==0||actionMasked==5)&&
       TouchHud_HandleSettingsTap(&ctrl,x,y,scrW,scrH)){ call_haptic(14); return; }
    uint32_t before=ctrl.pressedButtons;
    TouchCtrl_ProcessRawTouch(&ctrl,actionMasked,pointerId,x,y);
    if(ctrl.pressedButtons&~before) call_haptic(18); /* button press */
    float mag=sqrtf(ctrl.left.x*ctrl.left.x+ctrl.left.y*ctrl.left.y);
    if(mag>=0.98f&&!rimLatched){ rimLatched=1; call_haptic(10); } /* stick rim */
    if(mag<0.90f) rimLatched=0;
}
JNIEXPORT void JNICALL
Java_com_capsulecraft_TouchStickSurfaceView_nativeRenderFrame(JNIEnv*env,jobject thiz){
    (void)env;(void)thiz;
    /* camera + movement tick */
    camYaw += ctrl.right.x*0.055f*sensitivity;
    camPitch += ctrl.right.y*0.040f*sensitivity;
    if(camPitch<0.08f)camPitch=0.08f;
    if(camPitch>1.25f)camPitch=1.25f;
    float speed=(ctrl.heldButtons&BTN_SPRINT)?0.26f:0.14f;
    float velX,velZ; TouchCtrl_Compute3DMove(&ctrl,camYaw,speed,&velX,&velZ);
    posX+=velX; posZ+=velZ;
    if(velX*velX+velZ*velZ>1e-6f) playerYaw=atan2f(velX,velZ);
    if((ctrl.pressedButtons&BTN_JUMP)&&posY<=0.0f) velY=0.24f;
    if(posY>0.0f||velY>0.0f){ posY+=velY; velY-=0.014f; if(posY<0){posY=0;velY=0;} }
    TouchCtrl_BeginFrame(&ctrl);
    float camX=posX-sinf(camYaw)*cosf(camPitch)*6.0f;
    float camY=1.0f+sinf(camPitch)*6.0f;
    float camZ=posZ-cosf(camYaw)*cosf(camPitch)*6.0f;
    glClearColor(0.02f,0.01f,0.06f,1); glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST); glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    mat4 proj,view,vp;
    mat4_perspective(proj,60.0f,scrH?(float)scrW/scrH:1.78f,0.5f,100.0f);
    mat4_lookAt(view,camX,camY,camZ,posX,1.0f,posZ);
    mat4_multiply(vp,proj,view);
    /* island disc (flat plane r=10) + underside taper */
    { float buf[66*7]; int n=0;
      n=emit(buf,n,0,0,0,0.10f,0.07f,0.22f,1);
      for(int i=0;i<=48;i++){ float a=(float)i/48*6.2831853f;
          n=emit(buf,n,sinf(a)*10,0,cosf(a)*10,0.16f,0.10f,0.35f,1); }
      draw_verts(GL_TRIANGLE_FAN,buf,n/7,vp);
      n=0; n=emit(buf,n,0,-3.4f,0,0.08f,0.04f,0.18f,1);
      for(int i=0;i<=48;i++){ float a=(float)i/48*6.2831853f;
          n=emit(buf,n,sinf(a)*10,0,cosf(a)*10,0.13f,0.07f,0.28f,1); }
      draw_verts(GL_TRIANGLE_FAN,buf,n/7,vp); }
    /* grid chords + zenith beam */
    { float buf[90*7]; int n=0;
      for(int i=-10;i<=10;i++){ float e=sqrtf(100.0f-(float)(i*i));
          float r=i==0?0:0.35f,g=i==0?1:0.33f,b=i==0?0:0.5f;
          n=emit(buf,n,(float)i,0.01f,-e,r,g,b,1); n=emit(buf,n,(float)i,0.01f,e,r,g,b,1);
          n=emit(buf,n,-e,0.01f,(float)i,r,g,b,1); n=emit(buf,n,e,0.01f,(float)i,r,g,b,1); }
      n=emit(buf,n,0,0,0,0.96f,0.77f,0.26f,0.8f); n=emit(buf,n,0,9,0,0.96f,0.77f,0.26f,0.8f);
      draw_verts(GL_LINES,buf,n/7,vp); }
    /* root-complex rings beneath */
    for(int ring=0;ring<3;ring++){
        float buf[50*7]; int n=0;
        float rr=7.5f+ring*2.2f, yy=-3.2f-ring*1.5f;
        for(int i=0;i<=48;i++){ float a=(float)i/48*6.2831853f;
            n=emit(buf,n,sinf(a)*rr,yy,cosf(a)*rr,0.55f,0.36f,0.96f,0.5f); }
        draw_verts(GL_LINE_STRIP,buf,n/7,vp);
    }
    /* holographic Zenith portal rings x8 */
    for(int p=0;p<8;p++){
        float a=(float)p/8*6.2831853f;
        float px=sinf(a)*8.6f,pz=cosf(a)*8.6f,tx=cosf(a),tz=-sinf(a);
        float buf[26*7]; int n=0;
        for(int i=0;i<=24;i++){ float th=(float)i/24*6.2831853f;
            n=emit(buf,n,px+tx*cosf(th)*1.05f,1.25f+sinf(th)*1.25f,
                   pz+tz*cosf(th)*1.05f,0.13f,0.83f,0.93f,0.75f); }
        draw_verts(GL_LINE_STRIP,buf,n/7,vp);
    }
    /* avatar proxy humanoid boxes */
    float s=sinf(playerYaw),c=cosf(playerYaw);
    draw_box(vp,posX-0.14f*c,posY,posZ+0.14f*s,0.22f,0.84f,0.26f,playerYaw,0.12f,0.16f,0.23f);
    draw_box(vp,posX+0.14f*c,posY,posZ-0.14f*s,0.22f,0.84f,0.26f,playerYaw,0.12f,0.16f,0.23f);
    draw_box(vp,posX,posY+0.78f,posZ,0.60f,0.68f,0.34f,playerYaw,0.43f,0.16f,0.85f);
    draw_box(vp,posX-0.42f*c,posY+0.72f,posZ+0.42f*s,0.18f,0.72f,0.22f,playerYaw,0.30f,0.11f,0.58f);
    draw_box(vp,posX+0.42f*c,posY+0.72f,posZ-0.42f*s,0.18f,0.72f,0.22f,playerYaw,0.30f,0.11f,0.58f);
    draw_box(vp,posX,posY+1.47f,posZ,0.34f,0.38f,0.34f,playerYaw,0.91f,0.79f,0.66f);
    TouchOverlay_Draw(&ctrl,scrW,scrH);
    { static struct timespec last={0,0}; static float fps=0;
      struct timespec now; clock_gettime(CLOCK_MONOTONIC,&now);
      double dt=(now.tv_sec-last.tv_sec)+(now.tv_nsec-last.tv_nsec)/1e9;
      if(last.tv_sec&&dt>0) fps=fps*0.9f+(float)(1.0/dt)*0.1f;
      last=now;
      TouchHud_RenderGLES(&ctrl,fps,scrW,scrH); }
}
