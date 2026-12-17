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
