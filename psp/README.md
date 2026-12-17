# PSP 3D Nub Demo — D3M13N 𖤐 CAPSULECRAFT

By **Erik Ivan Rivera, DBA D3M13N 𖤐 CAPSULECRAFT** · MIT · SIMULATED demo scene, `external_actions_enabled=false`

Native PSPSDK / PPSSPP module: PSP analog-nub input with **radial deadzone
(0.18, for worn PSP-1000/2000/3000 nubs) + response curve (2.2)**,
camera-relative 3D movement, and a **virtual right-stick camera from the face
buttons** (Square/Circle = yaw −/+, Triangle/Cross = pitch −/+, GTA
Liberty/Vice City Stories style) driving a PSP GU 3D scene: 480×272, ground
grid ±10 with green axes, colored player cube (36 verts), third-person chase
camera (distance 6, pitch clamp 0.08–1.25 rad, start 0.35), L/R triggers also
yaw the camera, speed 0.14, 60° perspective 16:9, on-screen HUD.

Browser mirror (same math, no install): https://supranode00.github.io/D3M13N-CAPSULECRAFT-CONTRA-SPIRAL-UNION/psp.html

## Files
- `psp_input.h` / `psp_input.c` — input state, button edge detection
  (held/pressed/released), radial deadzone + curve, `camX/camY` face-button
  camera, `PspInput_Compute3DMove()` camera-relative XZ velocity.
- `main.c` — exit callbacks, GU setup, grid + cube, chase camera, HUD.
- `Makefile` — `TARGET=psp_3d_nub`, links `-lpspgum -lpspgu -lpspctrl
  -lpspdisplay -lpspge -lm` (libm for sqrtf/powf/sinf/cosf/atan2f).

## Build (one line, Docker)
```bash
docker run --rm -v "$(pwd):/src" -w /src pspdev/pspdev make
```
Linux / Windows MSYS2 with PSPSDK installed: just `make` in this directory
(`psp-config` must be on PATH). Output: `EBOOT.PBP`.

## Run
- **PPSSPP:** open `EBOOT.PBP` directly.
- **Real PSP (CFW):** copy to `/PSP/GAME/NUBDEMO/EBOOT.PBP` on the memory stick.

## Controls
| Input | Action |
|---|---|
| Analog nub | Move (camera-relative) |
| Square / Circle | Camera yaw − / + |
| Triangle / Cross | Camera pitch − / + |
| L / R triggers | Camera yaw − / + |

## Notes / fixes vs the pasted spec
- Guards added in `PspInput_Update`: deadzone clamped to [0, 0.95] (≥1 would
  divide by zero in the rescale) and curve exponent floored at 0.1
  (`powf(x, ≤0)` is degenerate); negative axis clamp added for symmetry.
- Everything else is Erik's spec as supplied. No live hardware claim is made
  by the browser simulator; a browser gamepad there is your own device only.

## Controller facts (PSP hardware)
- The PSP controller defaults to **digital-only**: you must call
  `sceCtrlSetSamplingCycle(0)` + `sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG)`
  (done in `PspInput_Init`) or `Lx/Ly` never update.
- This module uses `sceCtrlPeekBufferPositive` (**non-blocking** — returns the
  latest sample immediately, ideal for a fixed game loop).
  `sceCtrlReadBufferPositive` instead **blocks** until a new sample arrives.
- `Lx/Ly` are bytes 0–255, center ~128 (up = smaller Ly).
- `Rx/Ry` right-stick bytes exist only with a **PSP Go + DualShock 3**,
  **PS Vita** (Adrenaline), or **RJOY_TOUCH**-style mods. On stock PSP they
  stay centered; `psp_input.c` uses them for camera only when they deviate
  from center, face buttons remain the fallback. Targets: real hardware,
  PPSSPP, Vita Adrenaline.
- Optional VFPU math (`psp_vfpu_math.h`, `-DPSP_VFPU_MATH`): vsqrt/vsin/vcos
  with quadrant scaling (rad × 2/π). **UNVERIFIED** until built with pspdev
  Docker and run in PPSSPP — not claimed tested on hardware. Default build
  uses libm.
- Scene direction: browser `psp.html` renders the avatar on a floating
  island in the ethereal matrix inside a root complex, hologram gateways at
  Zenith-axis portals, no vehicles. Native cube is a labelled avatar-proxy.

## VFPU Full build (audio, swizzle, stick HUD)
`TARGET=psp_3d_vfpu_full`, OBJS main/psp_input/psp_audio, LIBS include
`-lpspvfpu -lpsprtc -lpspaudiolib -lpspaudio`. Docker one-liner unchanged.
- `psp_audio.c`: pspaudiolib channel-0 callback thread, fundamental+harmonic
  synth (0.6/0.4), movement pitch 95+140·speed Hz, volume 0 or 0.25+0.75·speed.
  Browser mirror is consent-first WebAudio (button start, mute toggle, no autoplay).
- 64×64 RGBA8888 checker/border texture, 16×8-block swizzle +
  `sceKernelDcacheWritebackAll`, GU swizzled tex mode on avatar boxes.
- 2D stick HUD (outer/deadzone rings, raw red vs filtered green), RTC FPS,
  VRAM draw-buffer telemetry. Native scene: island disc grid + 8 portal rings
  + zenith beam + textured humanoid avatar; browser remains canonical.
- **UNVERIFIED**: VFPU/audio/swizzle/pspvfpu paths not yet built with pspdev
  Docker or run in PPSSPP/hardware. Host fallback (libm) is compile-tested.
