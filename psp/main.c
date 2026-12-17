/* PSP GU 3D nub demo: ground grid, player cube, third-person chase camera.
   Erik Ivan Rivera, DBA D3M13N CAPSULECRAFT. MIT. SIMULATED demo scene. */
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspdebug.h>
#include <pspgu.h>
#include <pspgum.h>
#include <math.h>
#include <string.h>
#include "psp_input.h"
#ifdef PSP_VFPU_MATH
#include "psp_vfpu_math.h"
#define PSP_SINF vfpu_sinf
#define PSP_COSF vfpu_cosf
#else
#define PSP_SINF sinf
#define PSP_COSF cosf
#endif
PSP_MODULE_INFO("PSP3DNubDemo", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
static int exit_callback(int a,int b,void*c){(void)a;(void)b;(void)c;sceKernelExitGame();return 0;}
static int callback_thread(SceSize args, void *argp){
    (void)args;(void)argp;
    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid); sceKernelSleepThreadCB(); return 0;
}
#define BUF_W 512
#define SCR_W 480
#define SCR_H 272
static unsigned int __attribute__((aligned(16))) list[262144];
typedef struct { unsigned int color; float x,y,z; } Vertex;
/* Ground grid +-10, 1-unit lines, green axes (drawn as line strips per row/col) */
static Vertex gridVerts[42*2];
static int buildGrid(void){
    int n=0;
    for(int i=-10;i<=10;i++){
        unsigned int c = (i==0)?0xFF00FF00:0xFF555555;
        gridVerts[n++]=(Vertex){c,(float)i,0,-10};
        gridVerts[n++]=(Vertex){c,(float)i,0, 10};
        gridVerts[n++]=(Vertex){c,-10,0,(float)i};
        gridVerts[n++]=(Vertex){c, 10,0,(float)i};
    }
    return n;
}
/* Avatar-proxy cube (placeholder for the avatar model), 36 verts, y 0..1.
   Browser psp.html renders the procedural humanoid avatar on a floating
   island; native keeps this labelled proxy. No vehicles in either scene. */
static const Vertex cubeVerts[36] = {
 {0xFF0000FF,-.5f,0,.5f},{0xFF0000FF,.5f,0,.5f},{0xFF0000FF,.5f,1,.5f},
 {0xFF0000FF,-.5f,0,.5f},{0xFF0000FF,.5f,1,.5f},{0xFF0000FF,-.5f,1,.5f},
 {0xFF00FF00,.5f,0,-.5f},{0xFF00FF00,-.5f,0,-.5f},{0xFF00FF00,-.5f,1,-.5f},
 {0xFF00FF00,.5f,0,-.5f},{0xFF00FF00,-.5f,1,-.5f},{0xFF00FF00,.5f,1,-.5f},
 {0xFFFF0000,-.5f,0,-.5f},{0xFFFF0000,-.5f,0,.5f},{0xFFFF0000,-.5f,1,.5f},
 {0xFFFF0000,-.5f,0,-.5f},{0xFFFF0000,-.5f,1,.5f},{0xFFFF0000,-.5f,1,-.5f},
 {0xFF00FFFF,.5f,0,.5f},{0xFF00FFFF,.5f,0,-.5f},{0xFF00FFFF,.5f,1,-.5f},
 {0xFF00FFFF,.5f,0,.5f},{0xFF00FFFF,.5f,1,-.5f},{0xFF00FFFF,.5f,1,.5f},
 {0xFFFF00FF,-.5f,1,.5f},{0xFFFF00FF,.5f,1,.5f},{0xFFFF00FF,.5f,1,-.5f},
 {0xFFFF00FF,-.5f,1,.5f},{0xFFFF00FF,.5f,1,-.5f},{0xFFFF00FF,-.5f,1,-.5f},
 {0xFF00A5FF,-.5f,0,-.5f},{0xFF00A5FF,.5f,0,-.5f},{0xFF00A5FF,.5f,0,.5f},
 {0xFF00A5FF,-.5f,0,-.5f},{0xFF00A5FF,.5f,0,.5f},{0xFF00A5FF,-.5f,0,.5f},
};
int main(void){
    int thid = sceKernelCreateThread("update_thread", callback_thread, 0x11, 0xFA0, 0, 0);
    if (thid >= 0) sceKernelStartThread(thid, 0, 0);
    PspInput_Init();
    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_8888, (void*)0, BUF_W);
    sceGuDispBuffer(SCR_W, SCR_H, (void*)0x88000, BUF_W);
    sceGuDepthBuffer((void*)0x110000, BUF_W);
    sceGuOffset(2048-(SCR_W/2), 2048-(SCR_H/2));
    sceGuViewport(2048, 2048, SCR_W, SCR_H);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0,0,SCR_W,SCR_H); sceGuEnable(GU_SCISSOR_TEST);
    sceGuDepthFunc(GU_GEQUAL); sceGuEnable(GU_DEPTH_TEST);
    sceGuFrontFace(GU_CW); sceGuShadeModel(GU_SMOOTH);
    sceGuEnable(GU_CULL_FACE);
    sceGuFinish(); sceGuSync(0,0);
    sceDisplayWaitVblankStart(); sceGuDisplay(GU_TRUE);
    pspDebugScreenInit();
    int gridCount = buildGrid();
    PspInputState input = {0};
    float posX=0, posZ=0, playerYaw=0, camYaw=0, camPitch=0.35f;
    const float camDist = 6.0f;
    while (1){
        PspInput_Update(&input, 0.18f, 2.2f); /* worn-nub deadzone, fine low-speed curve */
        camYaw += input.camX * 0.045f;
        if (input.held & PSP_CTRL_LTRIGGER) camYaw -= 0.04f;
        if (input.held & PSP_CTRL_RTRIGGER) camYaw += 0.04f;
        camPitch += input.camY * 0.035f;
        if (camPitch < 0.08f) camPitch = 0.08f;
        if (camPitch > 1.25f) camPitch = 1.25f;
        float velX=0, velZ=0;
        PspInput_Compute3DMove(&input, camYaw, 0.14f, &velX, &velZ);
        posX += velX; posZ += velZ;
        if (velX*velX + velZ*velZ > 0.000001f) playerYaw = atan2f(velX, velZ);
        float camX = posX - PSP_SINF(camYaw)*PSP_COSF(camPitch)*camDist;
        float camY = 1.0f + PSP_SINF(camPitch)*camDist;
        float camZ = posZ - PSP_COSF(camYaw)*PSP_COSF(camPitch)*camDist;
        sceGuStart(GU_DIRECT, list);
        sceGuClearColor(0xFF1A0B2E); sceGuClearDepth(0);
        sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);
        sceGumMatrixMode(GU_PROJECTION); sceGumLoadIdentity();
        sceGumPerspective(60.0f, 16.0f/9.0f, 0.5f, 100.0f);
        sceGumMatrixMode(GU_VIEW); sceGumLoadIdentity();
        { ScePspFVector3 eye={camX,camY,camZ}, ctr={posX,1.0f,posZ}, up={0,1,0};
          sceGumLookAt(&eye,&ctr,&up); }
        sceGumMatrixMode(GU_MODEL); sceGumLoadIdentity();
        sceGuDisable(GU_CULL_FACE);
        sceGumDrawArray(GU_LINES, GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_3D, gridCount, 0, gridVerts);
        sceGuEnable(GU_CULL_FACE);
        { ScePspFVector3 t={posX,0,posZ}; sceGumTranslate(&t);
          sceGumRotateY(playerYaw); }
        sceGumDrawArray(GU_TRIANGLES, GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_3D, 36, 0, cubeVerts);
        sceGuFinish(); sceGuSync(0,0);
        pspDebugScreenSetXY(0,0);
        pspDebugScreenPrintf("Raw Nub:(%3u,%3u) Filtered:(%+.3f,%+.3f) Cam:(%+.0f,%+.0f)\n",
            input.rawX,input.rawY,input.moveX,input.moveY,input.camX,input.camY);
        pspDebugScreenPrintf("Pos XZ:(%+.2f,%+.2f) Yaw:%.2f Pitch:%.2f avatar-proxy SIMULATED\n",
            posX,posZ,camYaw,camPitch);
        sceDisplayWaitVblankStart(); sceGuSwapBuffers();
    }
    return 0;
}
