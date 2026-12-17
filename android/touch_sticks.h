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
enum { BTN_JUMP=1<<0, BTN_SPRINT=1<<1, BTN_INTERACT=1<<2 };
typedef struct {
    VirtualStick left;      /* movement */
    VirtualStick right;     /* camera */
    float screenW, screenH;
    float maxRadiusPx;      /* 20% of screen height */
    float deadzone;         /* 0.16 */
    float curve;            /* 2.0 */
    bool floatingOrigin;
    float screenWidth, screenHeight; /* aliases kept in sync with screenW/H */
    uint32_t heldButtons, pressedButtons, releasedButtons;
    int32_t buttonPointerId[3];      /* JUMP/SPRINT/INTERACT, -1 = free */
} DualTouchController;
struct AInputEvent;
void TouchCtrl_Init(DualTouchController *c, float screenW, float screenH);
void TouchCtrl_Resize(DualTouchController *c, float screenW, float screenH);
/* Returns 1 if event consumed. Handles AMotionEvent multi-touch and
   AINPUT_SOURCE_JOYSTICK passthrough. */
int TouchCtrl_HandleInput(DualTouchController *c, const struct AInputEvent *event);
/* Shared raw path (JNI + AMotionEvent). actionMasked uses AMOTION_EVENT_ACTION_*
   values: 0 DOWN,1 UP,2 MOVE,3 CANCEL,5 POINTER_DOWN,6 POINTER_UP. */
int TouchCtrl_ProcessRawTouch(DualTouchController *c, int actionMasked,
                              int32_t pointerId, float x, float y);
/* Call at frame start after consuming pressed/released edges. */
void TouchCtrl_BeginFrame(DualTouchController *c);
/* Button hitbox center/radius in px: index 0 JUMP,1 SPRINT,2 INTERACT. */
void TouchCtrl_ButtonHitbox(const DualTouchController *c, int index,
                            float *cx, float *cy, float *r);
void TouchCtrl_Compute3DMove(const DualTouchController *c, float cameraYawRad,
                             float speed, float *outVelX, float *outVelZ);
#endif
