#ifndef TOUCH_HUD_TEXT_H
#define TOUCH_HUD_TEXT_H
#include "touch_sticks.h"
/* 7-segment GLES2 telemetry HUD + settings pills.
   FLOAT on/off, DZ cycle 0.10/0.16/0.25, RAD cycle 15/19/24% height. */
void TouchHud_InitGLES(void);
/* Returns 1 if tap hit a settings pill (and applied it to ctrl). */
int TouchHud_HandleSettingsTap(DualTouchController *ctrl, float x, float y,
                               int width, int height);
void TouchHud_RenderGLES(const DualTouchController *ctrl, float fps,
                         int width, int height);
#endif
