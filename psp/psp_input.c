#include "psp_input.h"
#include <math.h>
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
    float magnitude = sqrtf(nx*nx + ny*ny);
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
    float sinYaw = sinf(cameraYawRad), cosYaw = cosf(cameraYawRad);
    *outVelX = (forward * sinYaw + strafe * cosYaw) * speed;
    *outVelZ = (forward * cosYaw - strafe * sinYaw) * speed;
}
