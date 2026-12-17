# Android dual touch sticks — PSP attributes converted

By **Erik Ivan Rivera, DBA D3M13N 𖤐 CAPSULECRAFT** · MIT · SIMULATED scene,
`external_actions_enabled=false`

**UNVERIFIED on device/NDK until Erik builds it in Termux/NDK.** Host
syntax-check with stub `android/input.h` passed (stubs not committed).

## PSP → Android attribute conversion
| PSP (`psp/`) | Android (`android/`) |
|---|---|
| `Lx/Ly` bytes 0–255 center 128 | Left virtual stick `rawX/rawY` 0–255 center 128 |
| `Rx/Ry` + face-button camera (Square/Circle/Triangle/Cross) | Right virtual stick (camera) |
| `PSP_CTRL_*` buttons | Touch zones (left half move / right half camera) + joystick passthrough |
| Radial deadzone 0.18 | 0.16 (touch-tuned) |
| Response curve 2.2 | 2.0 |
| `vfpu_sincosf` / VFPU math | libm `sinf/cosf/sqrtf/powf` |
| PSP GU (`pspgu/pspgum`) | OpenGL ES (scene port note; not included here) |
| `sceCtrlPeekBufferPositive` poll | `AMotionEvent` multi-touch + `AINPUT_SOURCE_JOYSTICK` (`AXIS_X/Y`, `AXIS_Z/RZ`) |

Floating origin: each stick anchors where the thumb lands; max radius = 20%
of screen height. Simultaneous multi-touch tracked by pointerId.
Bug-fix noted: `ACTION_CANCEL` resets both sticks (its pointer index is not
meaningful — indexing it can read an invalid pointer).

## NDK usage
```c
DualTouchController ctrl;
TouchCtrl_Init(&ctrl, width, height);
// in onInputEvent:  TouchCtrl_HandleInput(&ctrl, event);
// per frame tick:
camYaw   += ctrl.right.x * 0.045f;
camPitch += ctrl.right.y * 0.035f;
if (camPitch < 0.08f) camPitch = 0.08f;
if (camPitch > 1.25f) camPitch = 1.25f;
float velX, velZ;
TouchCtrl_Compute3DMove(&ctrl, camYaw, 0.14f, &velX, &velZ);
```

## Termux compile
```bash
clang -shared -fPIC -O2 touch_sticks.c -o libtouch_sticks.so -landroid -lm
```

Browser mirror (dual touch sticks on the island scene):
https://supranode00.github.io/D3M13N-CAPSULECRAFT-CONTRA-SPIRAL-UNION/psp.html
