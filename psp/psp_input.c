#include "psp_input.h"
#include <math.h>
#ifdef PSP_VFPU_MATH
#include "psp_vfpu_math.h"  /* UNVERIFIED until built with pspdev/PPSSPP */
#define PSP_SQRTF vfpu_sqrtf
#define PSP_SINF vfpu_sinf
#define PSP_COSF vfpu_cosf
#else
#define PSP_SQRTF sqrtf
#define PSP_SINF sinf
#define PSP_COSF cosf
#endif
static uint32_t s_prevButtons = 0;
void PspInput_Init(void){
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
}
void PspInput_Update(PspInputState *state, float deadzone, float curveExponent){
    SceCtrlData pad;
    sceCtrlPeekBufferPositive(&pad, 1);
    state->held = pad.Buttons;
    state->pressed = pad.Buttons & ~s_prevButtons;
    state->released = ~pad.Buttons & s_prevButtons;
    s_prevButtons = pad.Buttons;
    /* Virtual right stick: Square/Circle = cam yaw -/+, Triangle/Cross = pitch -/+ */
    state->camX = ((pad.Buttons & PSP_CTRL_CIRCLE) ? 1.0f : 0.0f)
                - ((pad.Buttons & PSP_CTRL_SQUARE) ? 1.0f : 0.0f);
    state->camY = ((pad.Buttons & PSP_CTRL_CROSS) ? 1.0f : 0.0f)
                - ((pad.Buttons & PSP_CTRL_TRIANGLE) ? 1.0f : 0.0f);
    state->rawX = pad.Lx; state->rawY = pad.Ly;
    state->rawRx = pad.Rx; state->rawRy = pad.Ry;
    /* Optional right stick (Go+DS3/Vita/RJOY_TOUCH): if Rx/Ry deviate from
       center beyond a small deadband, they drive the camera; face buttons
       remain the fallback on stock PSP hardware (Rx/Ry stay 128 there). */
    { float rx = ((float)pad.Rx - 128.0f) / 128.0f;
      float ry = ((float)pad.Ry - 128.0f) / 128.0f;
      if (rx > 0.15f || rx < -0.15f) state->camX = rx > 1.0f ? 1.0f : (rx < -1.0f ? -1.0f : rx);
      if (ry > 0.15f || ry < -0.15f) state->camY = ry > 1.0f ? 1.0f : (ry < -1.0f ? -1.0f : ry); }
    float nx = ((float)pad.Lx - 128.0f) / 128.0f;
    float ny = ((float)pad.Ly - 128.0f) / 128.0f;
    if (nx > 1.0f) nx = 1.0f;
    if (nx < -1.0f) nx = -1.0f;
    if (ny > 1.0f) ny = 1.0f;
    if (ny < -1.0f) ny = -1.0f;
    /* Guards (bug-fix vs pasted spec): deadzone>=1 divides by zero in the
       rescale; curveExponent<=0 makes powf degenerate. Clamp both. */
    if (deadzone < 0.0f) deadzone = 0.0f;
    if (deadzone > 0.95f) deadzone = 0.95f;
    if (curveExponent < 0.1f) curveExponent = 0.1f;
    float magnitude = PSP_SQRTF(nx*nx + ny*ny);
    if (magnitude <= deadzone){ state->moveX = 0.0f; state->moveY = 0.0f; }
    else {
        float clampedMag = magnitude > 1.0f ? 1.0f : magnitude;
        float normalizedMag = (clampedMag - deadzone) / (1.0f - deadzone);
        float curvedMag = powf(normalizedMag, curveExponent);
        state->moveX = (nx / magnitude) * curvedMag;
        state->moveY = (ny / magnitude) * curvedMag;
    }
}
void PspInput_Compute3DMove(const PspInputState *state, float cameraYawRad,
                            float speed, float *outVelX, float *outVelZ){
    float forward = -state->moveY, strafe = state->moveX;
    float sinYaw = PSP_SINF(cameraYawRad), cosYaw = PSP_COSF(cameraYawRad);
    *outVelX = (forward * sinYaw + strafe * cosYaw) * speed;
    *outVelZ = (forward * cosYaw - strafe * sinYaw) * speed;
}
