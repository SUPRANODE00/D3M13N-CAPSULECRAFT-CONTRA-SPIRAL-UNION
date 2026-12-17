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

## JNI / GLES2 / haptics app
Files: `jni_bridge.c` (JNI_OnLoad, haptic callback cache with global ref +
GetEnv/AttachCurrentThread check for render thread, mat4 identity/multiply/
perspective/lookAt/translate/rotateY, shader helpers, nativeInitGL/Resize/
OnTouch/RenderFrame/SetSettings), `touch_overlay_gles.c/.h` (rings/knobs/
buttons), `TouchStickSurfaceView.kt` (VibratorManager S+, VibrationEffect
O+, fallback), `MainActivity.kt` + `AndroidManifest.xml` (landscape,
fullscreen immersive, VIBRATE permission, configChanges), `CMakeLists.txt`.
Repairs vs Erik's truncated paste: `mat4_multiply` completed (column-major),
missing APIs implemented in touch_sticks (`TouchCtrl_ProcessRawTouch`,
`TouchCtrl_BeginFrame`, `BTN_JUMP/SPRINT/INTERACT`, held/pressed/released,
`screenWidth/Height`), overlay written fresh. Jump velY 0.24 / gravity
0.014, sprint 0.26 vs walk 0.14, camera 0.055/0.040 pitch clamp 0.08–1.25,
haptics 18ms button / 10ms stick rim ≥0.98 (reset <0.90).
Telemetry: FPS + raw 0–255 both sticks in browser HUD; native GLES overlay
draws rings/buttons only — bitmap text not implemented (documented; add a
Kotlin HUD TextView or segment digits if wanted).
Settings: browser sliders (deadzone/curve/sensitivity, floating/fixed
origin toggle); native `nativeSetSettings(deadzone,curve,sensitivity,floating)`.
Termux: `clang -shared -fPIC -O2 touch_sticks.c touch_overlay_gles.c touch_hud_text.c jni_bridge.c -o libtouch_sticks.so -landroid -lGLESv2 -lm`
(needs JDK jni.h + NDK headers on include path). **UNVERIFIED on device.**

Packaging: manifest xmlns fixed to `http://schemas.android.com/apk/res/android`
(paste had invalid `http://android.com`), `sensorLandscape`, label
"D3M13N Touch Sticks", VIBRATE, glEsVersion 0x00020000. MainActivity:
WindowInsetsController (R+), sticky flags fallback, cutout shortEdges (P+).
`touch_hud_text.c`: 7-segment GLES2 telemetry (FPS, L/R raw 0–255) +
settings pills FLOAT on/off, DZ 0.10/0.16/0.25, RAD 15/19/24% height;
settings tap haptic 14ms. No APK built/signed this turn.
