# D3M13N 𖤐 CAPSULECRAFT — Contra-Generative Spiral Union v1.1

**By Erik Ivan Rivera, DBA D3M13N 𖤐 CAPSULECRAFT** · Open source (MIT)

> Every generation creates a counter-generation. Every counter-generation
> produces refinement. Every refinement contributes to collective continuity.

A cooperative intelligence ecosystem prototype: six independently functioning
agents continuously **generate, challenge, verify, improve, and exchange**
knowledge — an intelligence organism of specialized nodes, not one centralized AI.

```
GENERATE → CONTRADICT → INVESTIGATE → VALIDATE → RECONSTRUCT → PRESERVE → DISTRIBUTE
```

**Live dashboard (GitHub Pages):** https://supranode00.github.io/D3M13N-CAPSULECRAFT-CONTRA-SPIRAL-UNION/

> **Important distinction:** GitHub Pages hosts the static website — a
> browser-side demonstration. The full Python API and SQLite history run
> locally or require a separately hosted backend. The prototype agents are
> deterministic rule-based functions labelled **SIMULATED** (no LLM, no
> network). `external_actions_enabled=false`; preservation requires explicit
> human approval; DISTRIBUTE is a ledger export the human chooses to share —
> nothing is sent anywhere.

## Reality Alignment Compartment-Window (Avatar Cortex)

`avatar.html` · `pov.html` (Reality POV World — GTA-style humanoid third-person simulated Houston/global server map, EPSILON zero-spoof) unifies the Cubicle Matrix HD Avatar (transparent head, cortex
core, memory rings, cubicles ALPHA–DELTA, orb; POV visor / follow / omni orb
cameras) with the six reasoning roles. **v1.3.1 font-type correction** (printed text from Erik's supplied font-reference images removed from site/README; only the font types are kept — Great Vibes script + Pirata One blackletter, taglines now Capsulecraft) on **v1.3.0 DRIE bot-head function** (`compartment.html` — DRIE v1.0 Dual-Rotational Intelligence Engine inside the complex bot-head human-avatar model: Gen01 root CW + Gen02 counter CCW canvas, reciprocal feedback gain, phase/coherence readout, lineage registry, JSON telemetry export; Python `src/contra_spiral/drie.py` + tests; SIMULATED, physical actuation/RF/deployment DISABLED, external_actions_enabled=false) on **v1.2.0 compartment expansion** (`compartment.html` — agent model registry symbolic codes only: GNH Oct 2015 backing-representative compartment, FINRA/Brightspeed/Wheelhouse labels with no affiliation claimed, −1 polarity civilian pillar, WHEELHOUSE-ORIGIN, AMBB-KATY-2018, AD-COSIGNER-2018 timeline as Erik stated with no diagnosis asserted, no addresses/phones/names beyond codes; geographical module node converter local manual lat/lon → ENU/bearing/anti-pole/Hex/Nonary, coarse by default; Erik report panel (arterial constriction / cerebrovascular shortage as his own UNVERIFIED report, no diagnosis/causation asserted; organic endpoints Altura/water field/waterware as his attribution UNVERIFIED; human+hardware telemetry mapping SIMULATED consent-gated in-tab self-report log with purge/export), API services transmission gate UNVERIFIED, no transmission, external_actions_enabled=false, local payload preview/download + approval queue only) on **v1.1.9 parallel reality compartment injunction shared-host server** (`compartment.html` — bot-head six AI models, live UTC browser clock labelled, CW/CCW spiral canvas, radius-sweep schedule, manual/blank CSLI registry, Digital/Physical/Third-World compartments, shared-host tenants/quotas/isolation, injunction rules + approval queue + hash-chained audit; original CSS/SVG/canvas recreation of Erik's supplied references, supplied images not published, SIMULATED, EPSILON zero-spoof, external UNVERIFIED, external_actions_enabled=false) on **v1.1.8 menu-introduction typography** (Pirata One blackletter D3MON REVOLUTIONS large in boot/loading/menu, Great Vibes script animated reveal, blackletter menu tiles, script loading-tip headings; logo/blacklight posters kept) on **v1.1.7 blacklight death-metal poster main menu** (original fictional CSS/SVG band posters — Abyssal Choir, Grave Circuit, Void Harvest, Carrion Saints, Throne of Tides, Sepulchre Signal — torn UV poster wall in dark teal/green horror with violet/cyan/magenta glow and subtle tube flicker behind the menu; supplied album art used as style reference only, not published/copied; logo/fonts/readability kept) on **v1.1.6 Great Vibes script + dark theme** (headings/menu/mission titles in Great Vibes — Google Fonts elegant brush script closest to Erik's supplied reference, reference image not published; black/violet/cyan polish, readable body; titles/wanted/mission headings in Pirata One blackletter — Google Fonts spiky gothic closest to Erik's supplied blackletter reference (font type only), reference image not published) on **v1.1.5 launch/menu/pause/radio** (D3MON REVOLUTIONS logo splash `assets/logo-d3mon-revolutions.jpg`, boot→Ken Burns loading→aerial menu→sky-drop 260/95/22, Esc pause city map with waypoint pin, generated WebAudio radio + pursuit score) on the **v1.1.4 GTA architecture**: spatial-grid
sector streaming (`WorldGrid` + Python `WorldSpatialGrid`), unified
on-foot/vehicle controller with drift-grip handbrake, keyboard/touch/gamepad
input router, pulse-only loadouts with cover snap, wanted ★0–5 with simulated
patrol dispatch and evade cooldown, crouch/sprint states, and a procedural
character creator (wardrobe slots, morph sliders, blendshape presets, IK
targets, wetness/dirt, local JSON save/load — procedural, not a 4K skinned
mesh). Detail: [docs/gta-architecture.md](docs/gta-architecture.md). REST `/api/v1/*`, JS + Python SDKs,
OpenAPI, SOAP WSDL adapter, HiveMQ MQTT topic spec, IPFS Kubo CID policy,
Android TWA/APK path, and BSD deployment are in `docs/` and `sdk/` — external
adapters stay **UNAVAILABLE** until configured and tested live.
Detail: [docs/reality-alignment-compartment.md](docs/reality-alignment-compartment.md).

**v1.1 EPSILON // REALITY ALIGNMENT** — fifth compartment and authoritative
observation layer: service registry with CONNECTED / DEGRADED / DISCONNECTED /
UNVERIFIED states (simulated never displays as connected), `/api/v1/reality/*`
endpoints, approval queue, audit log, rate limits, optional API-key auth with
roles, and OBSERVED / VERIFIED / INFERRED / SIMULATED / PENDING classifications.
Config contract in `.env.example` (defaults, not credentials).

## PSP 3D Nub module + simulator

Native PSPSDK/PPSSPP module in [`psp/`](psp/README.md): analog-nub radial
deadzone 0.18 + response curve 2.2, camera-relative 3D movement, virtual
right-stick camera from face buttons (Square/Circle yaw, Triangle/Cross pitch,
GTA LCS/VCS style), PSP GU scene (480×272, grid ±10, 36-vert cube, chase
camera). One-line Docker build:
`docker run --rm -v "$(pwd):/src" -w /src pspdev/pspdev make` in `psp/`, then
open `EBOOT.PBP` in PPSSPP or copy to `/PSP/GAME/NUBDEMO/`.
Browser mirror with the same math — avatar on a floating island in the ethereal matrix inside a root complex, hologram gateways at Zenith-axis portals, no vehicles (SIMULATED, `external_actions_enabled=false`):
https://supranode00.github.io/D3M13N-CAPSULECRAFT-CONTRA-SPIRAL-UNION/psp.html
Android conversion (dual touch sticks, PSP attributes → Android, UNVERIFIED on device): [`android/`](android/README.md)

## The six agents

| Stage | Agent | Node | Function |
|---|---|---|---|
| GENERATE | Generator | SOLAR-02 | Produce an initial structured solution |
| CONTRADICT | Contra | ORACLE-05 | Challenge assumptions, identify weaknesses |
| INVESTIGATE | Investigator | MANDALA-03 | Assess supplied evidence |
| VALIDATE | Validator | AXIS-04 | Test accuracy/reliability signals (never certifies truth) |
| RECONSTRUCT | Reconstructor | ATLAS-06 | Produce an improved, bounded solution |
| PRESERVE | Preserver | EVIDENCE-07 | Prepare result + provenance for the ledger (human-approved) |

ZENITH-01 is the human-supervised coordination role (the engine). DISTRIBUTE
exports the hash-chained evidence ledger.

## Run it

```bash
pip install .            # or: PYTHONPATH=src
python -m contra_spiral "A cooperative agent union may improve research quality because independent challenge exposes weak assumptions in 3 of 4 pilot tasks." \
  --evidence "pilot log" --evidence "review notes" --approve
python -m contra_spiral.server --port 8765   # local API + SQLite history
python -m unittest discover -s tests -v       # automated tests
```

Local API: `GET /health`, `GET /history`, `GET /ledger`, `POST /cycle`
`{"proposal": "...", "evidence": [...], "human_approved": true}` — binds to
127.0.0.1 by default.

## The seven potentials

1. **Collective intelligence** — specialized agents collaborate; compare multiple independent approaches instead of one answer.
2. **Contra-generative intelligence** — constructive opposition; disagreement made productive.
3. **Spiral-learning engine** — revisit prior conclusions; detect outdated knowledge; track why decisions change.
4. **Distributed AI union** — independent nodes (ZENITH-01 … EVIDENCE-07), authenticated permission-based communication, no central surrender.
5. **Planetary resource intelligence** — renewable forecasting, water/agriculture optimization, disaster preparedness, resilience and carbon accounting.
6. **Developer & educational ecosystem** — build agents, publish modules, challenge outputs, earn recognition (Observer → Student → Contributor → Architect → Validator → Steward).
7. **Continuity & institutional memory** — knowledge compartments, versioned records, decision provenance, revocable sharing; connects to MANDALA CORTEX and Capsulecraft continuity.

Full founding specification: [docs/vision.md](docs/vision.md) ·
Architecture: [docs/architecture.md](docs/architecture.md) ·
Roadmap V1.0→V5.0: [docs/roadmap.md](docs/roadmap.md) ·
Safeguards: [docs/safeguards.md](docs/safeguards.md) · [SECURITY.md](SECURITY.md)

## Safeguards (non-negotiable)

Human authorization for consequential actions · independent verification ·
transparent attribution and audit trails · data compartmentalization ·
consent-based participation · revocable permissions · protection against
malicious agents · no unauthorized surveillance, interception, or
interference. **Multiple agents agreeing does not make an answer true** —
evidence and independent testing remain authoritative. This is not a claim of
consciousness or independent physical capability.

## Sponsors & collaborators

Sponsorships, grants, educational memberships, research partnerships, and
commercial licensing are invited — see [SPONSOR.md](SPONSOR.md) and open a
sponsor-inquiry issue. Named recognition only with written sponsor confirmation.

Divisions: Capsulecraft Intelligence · Academy · Infrastructure ·
Regeneration · Research · Exchange · Continuity.

## Attribution

Erik Ivan Rivera, DBA D3M13N 𖤐 CAPSULECRAFT. Cite via [CITATION.cff](CITATION.cff).

## Announcement — Advocates & Game Developers

Advocates and game developers: contact Erik Ivan Rivera, DBA D3M13N 𖤐 CAPSULECRAFT, via **GitHub Issues** — https://github.com/SUPRANODE00/D3M13N-CAPSULECRAFT-CONTRA-SPIRAL-UNION/issues (no email/phone published). Collaborate on DRIE v1.0 bot-head dual-rotational engine, CELL site simulator modules (own-device, consent-gated, simulated), D3MON REVOLUTIONS POV game, and statement-architecture dialects for advocacy. Full text + sanitized threat model (Erik's report, UNVERIFIED, simulated, no named allegations): [ANNOUNCEMENT.md](ANNOUNCEMENT.md).
