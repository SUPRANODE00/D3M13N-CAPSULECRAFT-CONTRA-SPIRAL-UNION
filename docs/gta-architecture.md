# GTA-Style Architecture — Reality POV World (Three.js / WebGL)

By **Erik Ivan Rivera, DBA D3M13N 𖤐 CAPSULECRAFT**.

How the Reality POV World (`pov.html`) adapts open-world sandbox architecture —
third-person character/vehicle controllers, unified input mapping, and a
spatial grid for streaming world sectors — to the browser. Everything here is
**SIMULATED**: no live server, no real tracking, EPSILON zero-spoof,
`external_actions_enabled=false`, `human_approval_required=true`,
FreeBSD-first v1.1, OpenBSD Phase 2.

## Architecture grid

| Layer | Responsibility | This build (Three.js/WebGL) | State |
|---|---|---|---|
| Character controller | Third-person on-foot movement: walk / sprint / crouch, camera-relative heading, stamina | Avatar Cortex humanoid, WASD + analog stick, Shift/A sprint, Ctrl/X/R3 crouch (lowered profile, slower, quieter), walk-cycle limb animation | SIMULATED |
| Combat / cover | Loadouts, fire/reload/switch, cover snap, aim | **Pulse-only loadouts** (Pulse Pistol, Scatter Pulse, Longbeam, EMP Nova — damage/rate/magazine/reload/range/spread/pellets; tracers flash simulated targets, **no gore**): click/RT fire, scroll or D-pad switch, R reload, LT/right-click aim FOV; **Q cover snap** to streamed building geometry (crouched, move to break); ◎ pulse (Space/X), sweep (B), hover (H), day/-IR (C) | SIMULATED |
| Vehicle controller | Enter/exit, throttle/brake/reverse, speed-sensitive steering, handbrake drift | One unified controller, `ON_FOOT ⇄ IN_VEHICLE` (F / gamepad Y / touch 🚗); arcade physics: motor torque curve, ~32° max steer at rest falling with speed, lateral-grip model — handbrake drops grip so the rear slides (drift), body roll, spinning/steering wheels, chase-cam orbit | SIMULATED |
| Spatial grid & streaming | Partition the map into cells; only nearby sectors stay loaded | `WorldGrid` in `pov.html` (60 m cells, `activeRadius=2`, 5×5 window, deterministic seeded sector generation, geometry disposed on unload, traffic/NPCs simulate only inside the streamed radius) + Python `WorldSpatialGrid` (`src/contra_spiral/spatial_grid.py`, spec defaults 250 m cells, radius 2, `register` / `update_streaming`) | SIMULATED |
| AI traffic, pedestrians & wanted | Waypoint traffic, yield, traffic lights, crowd streaming, wanted stars, patrol dispatch, evade | Lane cars follow intersection waypoints, yield to slower traffic ahead and to the avatar, and stop on red (NS/EW 7 s phases, visible light poles); capsule pedestrians **despawn outside the streamed grid** and respawn inside loaded sectors; **wanted ★0–5**: pulse strikes / public discharge raise heat, patrol units (flashing lightbars, not player-enterable) spawn at the perimeter and pursue, breaking 85 m for a 6 s cooldown drops heat star by star until patrol stands down — all simulated game AI, no real enforcement | SIMULATED |
| Input router | One normalized input state from every device | `pollInput()` merges keyboard, touch buttons, and Gamepad API (standard mapping) into `moveX/moveY/throttle/steer/sprint/crouch/handbrake`; controllers never see the device. Right stick orbits the camera, RT/LT throttle/brake, Y enter/exit, B handbrake, X pulse, LB/RB cycle camera, Start world map | SIMULATED |
| Camera (spring-arm) | Orbit, over-the-shoulder aim, vehicle chase, collision | Spring-arm with smoothed arm length: [1] POV visor, [2] follow/orbit (drag, right stick), **OTS aim** (right-click/LT: shoulder offset, arm pulls to 4.2 m, **FOV 44**), **vehicle chase** arm ≥16 m settling behind the car, [3] omni-lens orb; building-collision clamp lifts the camera out of streamed geometry | SIMULATED |
| Reality alignment (EPSILON) | Distinguish visualized / calculated / received / verified | Server beacons and HUD services stay **UNVERIFIED · SIMULATED**; live location and ring BLE are consent-gated and labelled LIVE only on a real fix/pairing; a simulated connection never displays as connected | UNVERIFIED |

## Spatial grid & world streaming

Open-world games partition the map into fixed-size cells so only nearby
geometry, vehicles, and NPCs stay active in memory. The pattern Erik supplied
(`WorldGrid.cs`, Unity) is implemented twice, engine-free:

- **Browser** — `class WorldGrid` in `pov.html`: `cellSize=60`,
  `activeRadius=2`. Each frame the player's cell is computed with
  `worldToCell(x, z)`; crossing a cell boundary loads the new 5×5 sector
  window and unloads (disposing geometry) sectors that fell out of range.
  Sector contents are generated from a seeded RNG keyed by cell coordinates,
  so a sector rebuilt on return is identical. The HUD reports the current
  cell, loaded sector count, and cumulative loads/unloads.
- **Python** — `WorldSpatialGrid` in `src/contra_spiral/spatial_grid.py`:
  spec defaults `cell_size=250`, `active_radius=2`. `register(id, kind, x, z)`
  adds a labelled simulated entity; `update_streaming(player_x, player_z)`
  returns loaded/unloaded cells plus activated/deactivated entity ids.
  Covered by `tests/test_spatial_grid.py`.

## Unified character & vehicle controller

Adapted from the `SandboxController.cs` pattern (Unity CharacterController +
WheelColliders) to Three.js: a single controller with two modes.

- **ON_FOOT** — camera-relative analog movement, smooth heading turn,
  walk/sprint/crouch states with stamina, limb-swing animation, hover.
- **IN_VEHICLE** — entered/exited at the nearest labelled vehicle. Throttle
  and brake/reverse from W/S, left stick, or RT/LT; steering angle is
  speed-sensitive; velocity is decomposed into forward/lateral components and
  lateral velocity is killed by a grip factor — holding the handbrake
  (Space / B) lowers grip and sharpens turn-in, producing a drift slide.
  Wheels spin and front wheels visibly steer; the chase camera orbits and
  settles behind the vehicle.

## Input mapping

| Action | Keyboard | Touch | Gamepad (standard) |
|---|---|---|---|
| Move / steer+throttle | WASD / arrows | ◀▲▼▶ | Left stick |
| Sprint / boost | Shift | — | A / Cross, L3 |
| Crouch | Ctrl or X | — | R3 |
| Enter / exit vehicle | F | 🚗 | Y / Triangle |
| Throttle / brake-reverse | W / S | ▲ / ▼ | RT / LT |
| Handbrake (drift) | Space (driving) | — | B / Circle |
| Pulse | Space (on foot) | ◎ | X / Square |
| Orbit camera | Drag + wheel | Drag | Right stick |
| Cycle camera | 1 / 2 / 3 | Camera buttons | LB / RB |
| World map | 🌍 button | 🌍 button | Start |

## Reference notes

- Rockstar Games develops the Grand Theft Auto series in C++ on its
  proprietary RAGE (Rockstar Advanced Game Engine); that source is
  **closed-source** and nothing here derives from it. This build follows only
  the generic, widely documented architecture patterns above (sector
  streaming, unified controllers, input routing).
- The implementation target chosen for this project is **Three.js/WebGL** in
  the browser (plus the Python grid module for the local server/SDK side),
  not Unity C# or Unreal C++ — the supplied C# samples were used as design
  references and re-implemented, not copied.
- Open-source Three.js open-world templates (e.g. MIT-licensed third-person
  sandbox demos built on Three.js + physics + OpenStreetMap grids) show the
  same layering; this build is original code in that spirit, with simulated
  Houston geometry rather than real map data.
- Legacy GTA controller-rebind mods are a reference for how physical gamepad
  inputs map to internal actions; here the Gamepad API standard mapping is
  normalized by the input router instead.

## Combat, cover & wanted (simulated game loop)

- **Loadouts** — four pulse tools with distinct damage, fire rate, magazine,
  reload time, range, spread, and pellet count. Scroll wheel (on foot) or
  D-pad left/right switches; R / D-pad down reloads; click or RT fires;
  right-click or LT aims (FOV tightens). Hits flash simulated targets and
  award XP. Pulse-only: no gore, no real-world weapon modelling.
- **Cover** — Q snaps the avatar to the nearest streamed building face,
  crouched; moving hard breaks cover. Crouch (Ctrl/X/R3) lowers the profile
  anywhere; sprint (Shift/A/L3) drains stamina. HUD shows
  WALK / SPRINT / CROUCH / COVER / IN VEHICLE state.
- **Wanted & patrol dispatch** — heat 0–100 maps to ★0–5. Patrol units equal
  to the star count spawn at the perimeter (~105 m) and pursue with flashing
  lightbars; staying beyond 85 m for a 6-second evade cooldown sheds heat
  until the stars clear and patrol despawns. Entirely simulated.

## HD avatar pipeline (procedural character creator)

Honest scope: the avatar is **procedural Three.js geometry, not a 4K skinned
mesh** — no scanned/photogrammetry model, no texture-space masking. The
pipeline stages below are implemented as real-time procedural equivalents.

| Pipeline stage | Implementation in `pov.html` | State |
|---|---|---|
| Modular wardrobe | Jacket / pants / shoes / hair slots toggle independently; **slot masking** = garment shell covers the base part and pants swap the leg material (procedural masking, not texture alpha) | SIMULATED |
| Morph targets | Muscle / weight / jaw sliders scale torso, arms, chest core, and jaw volume in real time | SIMULATED |
| Facial blendshapes | Neutral / Focus / Grin / Stern presets move brows, eye scale, and mouth width/height | SIMULATED |
| Hand IK | Visual hand targets track weapon aim (aim/fire pose) and the steering position while driving; arms pose to the targets | SIMULATED |
| Foot IK | Foot-plant ring targets alternate with the walk cycle under each foot | SIMULATED |
| Wetness / dirt materials | Sliders drive suit roughness/metalness/darkening (wet sheen) and brown dirt tint on suit + jacket | SIMULATED |
| Eye / hair shaders | Iris + pupil size sliders over sclera/iris/pupil/glint eye meshes; hair specular sheen toggle drives hair roughness/metalness/emissive — visual material response, not a custom GLSL shader | SIMULATED |
| Skin & tattoo profile | Skin-tone slider; tattoo slots (chest spiral canvas decal, arm band, face stripe) toggle independently; all stored in the creator profile JSON | SIMULATED |
| Balance / ragdoll | 💥 impact button or G: STUMBLE (arm flail) → RAGDOLL (procedural fall pose, limb sprawl) → GET_UP (eased recovery) → BALANCED; movement locked while down; no injury model | SIMULATED |
| Character creator UI | 🎨 panel with all controls; **JSON save/load** to `localStorage` plus export/import text box — local browser only, nothing uploaded | SIMULATED |

## Missions, HUD, saves & replication (simulated)

| System | Implementation | State |
|---|---|---|
| Mission state machine | M01 reach Houston Origin waypoint → M02 enter vehicle → M03 escape wanted (★2+ then evade clear) → M04 free roam; simulated cash rewards ($250/$150/$500); definitions in `missions.tsv`, audited by `tools/audit_missions.sh` (cat/sed/awk, read-only) | SIMULATED |
| Rotating minimap radar | Heading-up rotation, sweep, server/traffic/patrol/mission blips **clamped to the perimeter** when out of range, rotating north marker | SIMULATED |
| Wanted HUD | ★0–5 stars **flash** at ★2+, patrol blips alternate red/blue | SIMULATED |
| Health / armor | Health + armor bars; armor absorbs 65% of impact/patrol-contact damage; simulated respawn at origin | SIMULATED |
| Checkpoint save | Auto-checkpoint on mission complete + 💾 button; `localStorage` restore on load | SIMULATED |
| Save-slot serializer | 3 slots + JSON export/import serializing cash, garage, weapons, missions, position, health/armor, wanted, creator profile — local only | SIMULATED |
| Multiplayer replication panel | Driver ownership / wanted / cash / mission mirror labelled **SIMULATED · UNVERIFIED** — no real multiplayer server, nothing transmitted | UNVERIFIED |

## Unreal Engine 5 equivalents (mapping, not a UE project)

For developers reading this build from a UE5 background. This project is
Three.js/WebGL + Python; the table maps each system to its UE5 counterpart
concept so the architecture transfers. No Unreal assets or code are used.

| This build | UE5 equivalent | Notes |
|---|---|---|
| Avatar on-foot controller (walk/sprint/crouch) | `ACharacter` + `UCharacterMovementComponent` (MaxWalkSpeed, crouch) | Camera-relative input vector, smooth rotation |
| Unified input router | Enhanced Input (`UInputMappingContext`, Input Actions) | One action set, per-device mappings |
| Spring-arm camera (orbit/OTS/chase) | `USpringArmComponent` + `UCameraComponent`, `bDoCollisionTest` | Arm length lerp, shoulder offset socket, FOV blend |
| Vehicle controller + drift grip | Chaos Vehicles (`UWheeledVehicleMovementComponent`) or custom arcade pawn | Torque/steer curves, lateral grip ≈ tire friction |
| WorldGrid sector streaming | World Partition (grid cells, streaming sources, HLOD) | Cell size + active radius ≈ loading range |
| Python `WorldSpatialGrid` | Server-side spatial hash / `FGrid` bookkeeping in a GameMode/Subsystem | register + update_streaming ≈ cell activation |
| Traffic waypoints/yield/lights | AIController + Behavior Trees + EQS, MassEntity traffic | Lane waypoints, yield checks, signal state |
| Crowd despawn outside grid | MassEntity / Niagara crowd with distance culling, actor pooling | Despawn/respawn inside streamed cells |
| Wanted stars + patrol dispatch | GameState heat system + AI spawner subsystem | Star count drives patrol spawn budget |
| Pulse loadouts / cover | Gameplay Ability System (GAS) abilities + cover system | Cooldowns, magazine/reload, cover snap |
| Character creator (wardrobe/morph/face) | Modular skeletal mesh parts, Morph Targets, AnimBP blendshapes | Slot masking ≈ hiding base mesh sections |
| Ragdoll balance states | Physics Asset ragdoll + `UPhysicalAnimationComponent`, get-up montage | Stumble → ragdoll → get-up state machine |
| EPSILON zero-spoof HUD | — (project-specific) | No UE equivalent; authoritative-state layer |

## Launch, pause map, radio (v1.1.5)

Boot splash with the **D3MON REVOLUTIONS / D3M13N CAPSULECRAFT** logo
(`assets/logo-d3mon-revolutions.jpg`, fade/zoom/glow, skippable after 1.5 s)
→ Ken Burns loading slideshow with tips/progress while grid sectors
pre-warm → live aerial-orbit main menu (Story / Online SIMULATED·UNVERIFIED /
Settings) → sky-drop transition 260 → 95 → 22 m into the shoulder camera,
input locked until settle. **Esc** pause menu freezes simulation: zoom/pan
city map with click waypoint pin (3D pillar + minimap blip), save/load and
settings tabs. Vehicle radio (**T**) cycles four generated-WebAudio stations
(no copyrighted tracks, static tuning burst, shared timeline); dynamic
pursuit score stems fade by wanted stars and duck under in-vehicle radio.
All SIMULATED, EPSILON zero-spoof, `external_actions_enabled=false`.

## Folder structure

```text
D3M13N-CAPSULECRAFT-CONTRA-SPIRAL-UNION/
├── index.html            Spiral dashboard (six agents, EPSILON panel)
├── avatar.html           Avatar Cortex — Cubicle Matrix + EPSILON window
├── pov.html              Reality POV World — GTA-architecture sandbox
│                         (WorldGrid streaming, unified controller,
│                          input router, loadouts/cover/wanted)
├── assets/logo-d3mon-revolutions.jpg  D3MON REVOLUTIONS logo
├── console.html          Live Online Console — compartment injunction,
│                         hosting-engine, global gamer settings
├── health.json           Static health record (SIMULATED)
├── manifest.webmanifest  PWA manifest (Android TWA path)
├── docs/
│   ├── gta-architecture.md            this document
│   ├── reality-alignment-v1.1-baseline.md
│   ├── reality-alignment-compartment.md
│   ├── bsd-deployment.md              FreeBSD-first, OpenBSD Phase 2
│   ├── architecture.md · vision.md · roadmap.md · safeguards.md
│   ├── mqtt.md · openapi.yaml · soap.wsdl · android-apk.md
├── src/contra_spiral/    Python package (contra-spiral-union)
│   ├── agents.py · engine.py · ledger.py · compartment.py · reality.py
│   ├── spatial_grid.py   WorldSpatialGrid (250 m cells, radius 2)
│   └── server.py         local REST server (EPSILON endpoints)
├── sdk/                  JavaScript + Python SDKs
├── examples/             runnable examples
└── tests/                unittest suite (spiral + spatial grid)
```

## Boundaries

- Simulated world, vehicles, combat, and wanted/patrol AI; server nodes
  UNVERIFIED; none of it is presented as live or operational.
- Live location and ring BLE remain consent-gated, in-tab only, coarse
  display; MAC is never read (browsers cannot) and never stored or sent.
- `external_actions_enabled=false`; human approval required for external
  actions; FreeBSD Jails/ZFS/rc.d remain architectural targets, not deployed.
