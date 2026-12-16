# Reality Alignment Server Compartment-Window

The unified platform: **Cubicle Matrix HD Avatar + Contra-Generative Spiral
Union** in one compartment-window (`avatar.html` on GitHub Pages; local API
for the full engine). Supplied by Erik Ivan Rivera 2026-12-16.

```
D3M13N CAPSULECRAFT → AVATAR HEAD-MODEL → CAPSULE CORTEX →
CONTRA-GENERATIVE ENGINE → MEMORY / REASONING / SPATIAL → API GATEWAY →
REST · SOAP · MQTT → IPFS KUBO · HIVE CLOUD · SDK → ANDROID APK · BSD DEPLOYMENT
```

## EPSILON // REALITY ALIGNMENT (v1.1)

Fifth compartment, authoritative observation layer. ALPHA Sensory · BETA
Motor · GAMMA Memory · DELTA Spatial · EPSILON Reality Alignment (actual
server state, evidence, service verification). Connection states CONNECTED /
DEGRADED / DISCONNECTED / UNVERIFIED — simulated never displays as connected.
Classifications OBSERVED / VERIFIED / INFERRED / SIMULATED / PENDING.
Endpoints `/api/v1/reality/{status,services,verify,evidence,events,compartments,approval}`
with optional API-key auth, roles, rate limits, audit log, approval queue.
MQTT reality topics and message schema in `src/contra_spiral/reality.py`;
config contract `.env.example` (PROJECT_VERSION=1.1.0,
BSD_DEPLOYMENT_TARGET=FREEBSD_COMPATIBLE — FreeBSD primary, OpenBSD separate).
IPFS Evidence Vault: versioned manifests, approved docs, verification
reports, public releases, non-sensitive records with CID + integrity hash;
private memory/credentials/personal info/sensitive telemetry never published.

## Avatar Cortex

Avatar Head (visual intelligence) · Cortex Core (contra-generative engine) ·
Memory Rings (compartmentalized continuity) · Sensory Node (authorized input)
· Motor Node (user-approved actions) · Spatial Node (3D/orb navigation) ·
Orb (distributed node visualization) · Evidence Vault (provenance).
Six reasoning roles behind the Avatar: Generator, Contrarian, Investigator,
Validator, Reconstructor, Archivist. Cubicles ALPHA/BETA/GAMMA/DELTA.
Camera modes: POV visor, follow, omni orb.

## Integration state — honest labels

| Technology | State in v1.0 |
|---|---|
| REST API | Implemented locally (`/api/v1/avatar/state`, `/nodes`, `/spiral/run`, `/memory/record`, `/evidence/{id}`); OpenAPI in `docs/openapi.yaml` |
| SOAP | Adapter envelope builder + `docs/soap.wsdl`; separate gateway, UNAVAILABLE until deployed/tested |
| HiveMQ Cloud MQTT | Topic spec `docs/mqtt.md`; broker blank — Erik supplies host/credentials via secure entry; UNAVAILABLE until tested live |
| IPFS Kubo | CID references for approved public artifacts only; private memory publication prohibited; UNAVAILABLE until a Kubo node is configured/tested |
| SDK | `sdk/js/capsulecraft.js`, `sdk/python/capsulecraft_client.py` |
| Android APK | PWA manifest + TWA wrap path (`docs/android-apk.md`); no APK binary claimed |
| BSD | FreeBSD/OpenBSD-compatible deployment (`docs/bsd-deployment.md`). License remains MIT unless Erik chooses BSD licensing — both readings covered, neither silently assumed |

Real-time APIs, MQTT, and IPFS must be tested against actual services before
being described as operational. A visual simulation is not evidence of a
live connection.

## Safeguards

`external_actions_enabled=false` · `human_approval_required=true` ·
`unauthorized_device_control=prohibited` ·
`private_memory_publication=prohibited` · `telemetry_consent_required=true`.
