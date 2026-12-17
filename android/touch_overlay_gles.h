#ifndef TOUCH_OVERLAY_GLES_H
#define TOUCH_OVERLAY_GLES_H
#include "touch_sticks.h"
/* GLES2 2D overlay: stick rings/knobs + action buttons.
   Telemetry text (FPS/raw) is drawn by the Kotlin HUD / browser HUD;
   GLES bitmap text intentionally not implemented (documented). */
void TouchOverlay_Init(void);
void TouchOverlay_Draw(const DualTouchController *c, int width, int height);
#endif
