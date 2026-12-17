#ifndef TOUCH_STICKS_H
#define TOUCH_STICKS_H
/* Dual virtual touch sticks: PSP attributes converted to Android.
   Left stick = PSP Lx/Ly movement; right stick = Rx/Ry + face-button camera.
   Radial deadzone 0.16, curve 2.0 (touch-tuned from PSP 0.18/2.2).
   UNVERIFIED on device/NDK until built in Termux/NDK.
   Erik Ivan Rivera, DBA D3M13N CAPSULECRAFT. MIT. */
#include <stdint.h>
#include <stdbool.h>
typedef struct {
    int32_t pointerId;      /* -1 = inactive */
    float anchorX, anchorY; /* floating origin (px) */
    float currentX, currentY;
    bool active;
    uint8_t rawX, rawY;     /* 0..255, center 128 — PSP Lx/Ly convention */
    float x, y;             /* filtered -1..+1 */
} VirtualStick;
typedef struct {
    VirtualStick left;      /* movement */
    VirtualStick right;     /* camera */
    float screenW, screenH;
    float maxRadiusPx;      /* 20% of screen height */
    float deadzone;         /* 0.16 */
    float curve;            /* 2.0 */
    bool floatingOrigin;
} DualTouchController;
struct AInputEvent;
void TouchCtrl_Init(DualTouchController *c, float screenW, float screenH);
void TouchCtrl_Resize(DualTouchController *c, float screenW, float screenH);
/* Returns 1 if event consumed. Handles AMotionEvent multi-touch and
   AINPUT_SOURCE_JOYSTICK passthrough. */
int TouchCtrl_HandleInput(DualTouchController *c, const struct AInputEvent *event);
void TouchCtrl_Compute3DMove(const DualTouchController *c, float cameraYawRad,
                             float speed, float *outVelX, float *outVelZ);
#endif
