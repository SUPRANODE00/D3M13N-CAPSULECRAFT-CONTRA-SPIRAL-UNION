/* PSP 3D VFPU Full: avatar on floating island in ethereal matrix / root
   complex, hologram gateways at Zenith-axis portals, NO vehicles.
   Swizzled texture, 2D stick HUD, RTC FPS, VFPU audio synth.
   UNVERIFIED until pspdev Docker build + PPSSPP run; browser psp.html is
   the canonical scene. Erik Ivan Rivera, DBA D3M13N CAPSULECRAFT. MIT. */
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspdebug.h>
#include <pspgu.h>
#include <pspgum.h>
#include <psprtc.h>
#include <pspvfpu.h>
#include <math.h>
#include <string.h>
#include "psp_input.h"
#include "psp_audio.h"
#ifdef PSP_VFPU_MATH
#include "psp_vfpu_math.h"
#define PSP_SINF vfpu_sinf
#define PSP_COSF vfpu_cosf
#define PSP_LENGTH2 vfpu_length2f
#else
#define PSP_SINF sinf
#define PSP_COSF cosf
static float host_length2f(float x,float y){ return sqrtf(x*x+y*y); }
#define PSP_LENGTH2 host_length2f
#endif
PSP_MODULE_INFO("PSP3DVfpuFull", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
static int exit_callback(int a,int b,void*c){(void)a;(void)b;(void)c;
    PspAudio_Shutdown(); sceKernelExitGame(); return 0;}
static int callback_thread(SceSize args, void *argp){
    (void)args;(void)argp;
    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid); sceKernelSleepThreadCB(); return 0;
}
#define BUF_W 512
#define SCR_W 480
#define SCR_H 272
#define FRAME_SIZE (BUF_W*SCR_H*4)
static unsigned int __attribute__((aligned(16))) list[262144];
static void *drawBufferPtr = (void*)0;
typedef struct { unsigned int color; float x,y,z; } Vertex;
typedef struct { float u,v; unsigned int color; float x,y,z; } TexVertex;
/* 64x64 RGBA8888 checker/border texture, swizzled 16x8 blocks */
static unsigned int __attribute__((aligned(16))) texRaw[64*64];
static unsigned int __attribute__((aligned(16))) texSwizzled[64*64];
static void build_texture(void){
    for(int y=0;y<64;y++) for(int x=0;x<64;x++){
        int border = (x<3||y<3||x>60||y>60);
        int checker = ((x/8)+(y/8))&1;
        texRaw[y*64+x] = border ? 0xFF22D3EE : (checker ? 0xFF6D28D9 : 0xFF1A1238);
    }
}
static void swizzle_texture(void){
    const unsigned char *src=(const unsigned char*)texRaw;
    unsigned char *dst=(unsigned char*)texSwizzled;
    int rowblocks = 64/16;
    for(int y=0;y<64;y++) for(int x=0;x<64;x++){
        int blockx=x/16, blocky=y/8;
        int blockIndex=blockx+blocky*rowblocks;
        int blockAddress=blockIndex*16*8*4;
        int offset=((y%8)*16+(x%16))*4;
        memcpy(dst+blockAddress+offset, src+(y*64+x)*4, 4);
    }
    sceKernelDcacheWritebackAll();
}
/* Island plane grid clipped to disc r=10 (chords), green axes */
static Vertex gridVerts[42*2];
static int buildGrid(void){
    int n=0;
    for(int i=-10;i<=10;i++){
        float e=sqrtf(100.0f-(float)(i*i));
        unsigned int c=(i==0)?0xFF00FF00:0xFF555577;
        gridVerts[n++]=(Vertex){c,(float)i,0,-e};
        gridVerts[n++]=(Vertex){c,(float)i,0, e};
        gridVerts[n++]=(Vertex){c,-e,0,(float)i};
        gridVerts[n++]=(Vertex){c, e,0,(float)i};
    }
    return n;
}
/* Portal rings: 8 hologram gateways at r=8.6, vertical rings facing center */
static Vertex portalVerts[8*25];
static int buildPortals(void){
    int n=0;
    for(int p=0;p<8;p++){
        float a=(float)p/8.0f*6.2831853f;
        float px=PSP_SINF(a)*8.6f, pz=PSP_COSF(a)*8.6f;
        float tx=PSP_COSF(a), tz=-PSP_SINF(a);
        for(int i=0;i<25;i++){
            float th=(float)i/24.0f*6.2831853f;
            portalVerts[n++]=(Vertex){0xFF22D3EE,
                px+tx*PSP_COSF(th)*1.05f, 1.25f+PSP_SINF(th)*1.25f,
                pz+tz*PSP_COSF(th)*1.05f};
        }
    }
    return n;
}
/* Textured unit box (36 verts) reused scaled for avatar body parts */
static TexVertex boxVerts[36];
static void buildBox(void){
    static const float F[6][4][3]={
      {{-.5f,0,.5f},{.5f,0,.5f},{.5f,1,.5f},{-.5f,1,.5f}},
      {{.5f,0,-.5f},{-.5f,0,-.5f},{-.5f,1,-.5f},{.5f,1,-.5f}},
      {{-.5f,0,-.5f},{-.5f,0,.5f},{-.5f,1,.5f},{-.5f,1,-.5f}},
      {{.5f,0,.5f},{.5f,0,-.5f},{.5f,1,-.5f},{.5f,1,.5f}},
      {{-.5f,1,.5f},{.5f,1,.5f},{.5f,1,-.5f},{-.5f,1,-.5f}},
      {{-.5f,0,-.5f},{.5f,0,-.5f},{.5f,0,.5f},{-.5f,0,.5f}}};
    static const int idx[6]={0,1,2,0,2,3};
    int n=0;
    for(int f=0;f<6;f++) for(int i=0;i<6;i++){
        const float *v=F[f][idx[i]];
        boxVerts[n++]=(TexVertex){v[0]+0.5f, v[1], 0xFFFFFFFF, v[0],v[1],v[2]};
    }
}
static void drawPart(float x,float y,float z,float sx,float sy,float sz,float yaw){
    sceGumPushMatrix();
    { ScePspFVector3 t={x,y,z}; sceGumTranslate(&t); }
    sceGumRotateY(yaw);
    { ScePspFVector3 s={sx,sy,sz}; sceGumScale(&s); }
    sceGumDrawArray(GU_TRIANGLES,
        GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_3D,
        36,0,boxVerts);
    sceGumPopMatrix();
}
/* 2D stick HUD: outer + deadzone rings, raw (red) vs filtered (green) */
typedef struct { unsigned int color; float x,y,z; } Vertex2D;
static void draw_2d_stick_hud(const PspInputState *in, float deadzone){
    const float cx=425.0f, cy=218.0f, r=40.0f;
    sceGumMatrixMode(GU_PROJECTION); sceGumLoadIdentity();
    sceGumOrtho(0,SCR_W,SCR_H,0,-1,1);
    sceGumMatrixMode(GU_VIEW); sceGumLoadIdentity();
    sceGumMatrixMode(GU_MODEL); sceGumLoadIdentity();
    sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_TEXTURE_2D);
    Vertex2D ring[65];
    for(int pass=0;pass<2;pass++){
        float rr = pass==0 ? r : r*deadzone;
        unsigned int col = pass==0 ? 0xFFAAAAAA : 0xFF00FFFF;
        for(int i=0;i<65;i++){ float a=(float)i/64.0f*6.2831853f;
            ring[i]=(Vertex2D){col,cx+PSP_COSF(a)*rr,cy+PSP_SINF(a)*rr,0}; }
        sceGumDrawArray(GU_LINE_STRIP,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,65,0,ring);
    }
    float rawNx=((float)in->rawX-128.0f)/128.0f;
    float rawNy=((float)in->rawY-128.0f)/128.0f;
    Vertex2D vec[4]={
        {0xFF0000FF,cx,cy,0},{0xFF0000FF,cx+rawNx*r,cy+rawNy*r,0},
        {0xFF00FF00,cx,cy,0},{0xFF00FF00,cx+in->moveX*r,cy+in->moveY*r,0}};
    sceGumDrawArray(GU_LINES,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,4,0,vec);
    sceGuEnable(GU_DEPTH_TEST);
}
int main(void){
    int thid=sceKernelCreateThread("update_thread",callback_thread,0x11,0xFA0,0,0);
    if(thid>=0) sceKernelStartThread(thid,0,0);
    PspInput_Init();
    PspAudio_Init();
    build_texture(); swizzle_texture(); buildBox();
    struct pspvfpu_context *vfpuCtx = pspvfpu_initcontext();
    if(vfpuCtx) pspvfpu_use_matrices(vfpuCtx, VMAT0, 0);
    sceGuInit();
    sceGuStart(GU_DIRECT,list);
    drawBufferPtr=(void*)0;
    sceGuDrawBuffer(GU_PSM_8888,drawBufferPtr,BUF_W);
    sceGuDispBuffer(SCR_W,SCR_H,(void*)FRAME_SIZE,BUF_W);
    sceGuDepthBuffer((void*)(FRAME_SIZE*2),BUF_W);
    sceGuOffset(2048-(SCR_W/2),2048-(SCR_H/2));
    sceGuViewport(2048,2048,SCR_W,SCR_H);
    sceGuDepthRange(65535,0);
    sceGuScissor(0,0,SCR_W,SCR_H); sceGuEnable(GU_SCISSOR_TEST);
    sceGuDepthFunc(GU_GEQUAL); sceGuEnable(GU_DEPTH_TEST);
    sceGuFrontFace(GU_CW); sceGuShadeModel(GU_SMOOTH);
    sceGuEnable(GU_CULL_FACE);
    sceGuFinish(); sceGuSync(0,0);
    sceDisplayWaitVblankStart(); sceGuDisplay(GU_TRUE);
    pspDebugScreenInit();
    int gridCount=buildGrid();
    int portalCount=buildPortals();
    PspInputState input={0};
    float posX=0,posZ=0,playerYaw=0,camYaw=0,camPitch=0.35f;
    const float camDist=6.0f;
    u64 lastTick=0; sceRtcGetCurrentTick(&lastTick);
    float fps=0;
    while(1){
        PspInput_Update(&input,0.18f,2.2f);
        camYaw += input.camX*0.045f;
        if(input.held&PSP_CTRL_LTRIGGER) camYaw-=0.04f;
        if(input.held&PSP_CTRL_RTRIGGER) camYaw+=0.04f;
        camPitch += input.camY*0.035f;
        if(camPitch<0.08f)camPitch=0.08f;
        if(camPitch>1.25f)camPitch=1.25f;
        float velX=0,velZ=0;
        PspInput_Compute3DMove(&input,camYaw,0.14f,&velX,&velZ);
        posX+=velX; posZ+=velZ;
        float speed01=PSP_LENGTH2(input.moveX,input.moveY);
        if(speed01>1.0f)speed01=1.0f;
        PspAudio_SetMovementPitch(speed01);
        if(velX*velX+velZ*velZ>0.000001f) playerYaw=atan2f(velX,velZ);
        float camX=posX-PSP_SINF(camYaw)*PSP_COSF(camPitch)*camDist;
        float camY=1.0f+PSP_SINF(camPitch)*camDist;
        float camZ=posZ-PSP_COSF(camYaw)*PSP_COSF(camPitch)*camDist;
        u64 now=0; sceRtcGetCurrentTick(&now);
        u64 res=sceRtcGetTickResolution();
        if(now>lastTick&&res) fps=(float)res/(float)(now-lastTick);
        lastTick=now;
        sceGuStart(GU_DIRECT,list);
        sceGuClearColor(0xFF0F0520); sceGuClearDepth(0);
        sceGuClear(GU_COLOR_BUFFER_BIT|GU_DEPTH_BUFFER_BIT);
        sceGumMatrixMode(GU_PROJECTION); sceGumLoadIdentity();
        sceGumPerspective(60.0f,16.0f/9.0f,0.5f,100.0f);
        sceGumMatrixMode(GU_VIEW); sceGumLoadIdentity();
        { ScePspFVector3 eye={camX,camY,camZ},ctr={posX,1.0f,posZ},up={0,1,0};
          sceGumLookAt(&eye,&ctr,&up); }
        sceGumMatrixMode(GU_MODEL); sceGumLoadIdentity();
        sceGuDisable(GU_TEXTURE_2D); sceGuDisable(GU_CULL_FACE);
        sceGumDrawArray(GU_LINES,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_3D,
                        gridCount,0,gridVerts);
        for(int p=0;p<8;p++)
            sceGumDrawArray(GU_LINE_STRIP,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_3D,
                            25,0,&portalVerts[p*25]);
        (void)portalCount;
        /* zenith-axis beam */
        { Vertex beam[2]={{0xFF00D7FF,0,0,0},{0xFF00D7FF,0,9,0}};
          sceGumDrawArray(GU_LINES,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_3D,2,0,beam); }
        sceGuEnable(GU_CULL_FACE);
        /* swizzled texture on avatar humanoid boxes */
        sceGuEnable(GU_TEXTURE_2D);
        sceGuTexMode(GU_PSM_8888,0,0,GU_TRUE); /* swizzled */
        sceGuTexImage(0,64,64,64,texSwizzled);
        sceGuTexFunc(GU_TFX_REPLACE,GU_TCC_RGBA);
        sceGuTexFilter(GU_LINEAR,GU_LINEAR);
        float s=PSP_SINF(playerYaw),c=PSP_COSF(playerYaw);
        drawPart(posX-0.14f*c,0,posZ+0.14f*s,0.22f,0.84f,0.26f,playerYaw); /* leg L */
        drawPart(posX+0.14f*c,0,posZ-0.14f*s,0.22f,0.84f,0.26f,playerYaw); /* leg R */
        drawPart(posX,0.78f,posZ,0.60f,0.68f,0.34f,playerYaw);              /* torso */
        drawPart(posX-0.42f*c,0.72f,posZ+0.42f*s,0.18f,0.72f,0.22f,playerYaw); /* arm L */
        drawPart(posX+0.42f*c,0.72f,posZ-0.42f*s,0.18f,0.72f,0.22f,playerYaw); /* arm R */
        drawPart(posX,1.47f,posZ,0.34f,0.38f,0.34f,playerYaw);              /* head */
        draw_2d_stick_hud(&input,0.18f);
        sceGuFinish(); sceGuSync(0,0);
        pspDebugScreenSetXY(0,0);
        pspDebugScreenPrintf("FPS:%.1f VRAM draw:%p Raw:(%3u,%3u) Out:(%+.3f,%+.3f)\n",
            fps,drawBufferPtr,input.rawX,input.rawY,input.moveX,input.moveY);
        pspDebugScreenPrintf("Island avatar Pos:(%+.2f,%+.2f) Yaw:%.2f Pitch:%.2f SIMULATED\n",
            posX,posZ,camYaw,camPitch);
        sceDisplayWaitVblankStart();
        drawBufferPtr=sceGuSwapBuffers();
    }
    if(vfpuCtx) pspvfpu_deletecontext(vfpuCtx);
    return 0;
}
