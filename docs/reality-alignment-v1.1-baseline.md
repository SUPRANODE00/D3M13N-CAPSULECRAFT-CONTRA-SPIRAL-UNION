# Reality Alignment Server — v1.1 revised baseline

Attribution: Erik Ivan Rivera, DBA D3M13N 𖤐 CAPSULECRAFT

Adopted 2026-12-16. **FreeBSD first** for v1.1; **OpenBSD is Phase 2
hardening**. This supersedes the earlier same-day decision to support
FreeBSD and OpenBSD simultaneously from the first release.

## Deployment targets

| Component | v1.1 | Future phase |
|---|---|---|
| Operating system | FreeBSD | OpenBSD hardening |
| REST API | FreeBSD Jail | POSIX-compatible port |
| SOAP gateway | FreeBSD Jail | OpenBSD adapter |
| MQTT adapter | FreeBSD Jail | OpenBSD adapter |
| IPFS Kubo | FreeBSD integration | Compatibility assessment |
| Evidence Vault | ZFS-backed storage | OpenBSD storage assessment |
| Avatar interface | Browser / Three.js | Platform-independent |
| Android client | Separate APK target | Independent release |

## Configuration baseline

```
PROJECT_NAME=D3M13N_CAPSULECRAFT
PROJECT_VERSION=1.1.0
BSD_DEPLOYMENT_TARGET=FREEBSD_COMPATIBLE
OPENBSD_SUPPORT=PHASE_2
AVATAR_CORTEX_ENABLED=true
REALITY_ALIGNMENT_ENABLED=true
REALITY_ALIGNMENT_COMPARTMENT=EPSILON
REST_API_ENABLED=true
SOAP_GATEWAY_ENABLED=true
IPFS_KUBO_ENABLED=true
HIVEMQ_MQTT_ENABLED=true
EVIDENCE_VAULT_BACKEND=ZFS
ADAPTER_ISOLATION=FREEBSD_JAILS
HUMAN_APPROVAL_REQUIRED=true
EXTERNAL_ACTIONS_ENABLED=false
PRIVATE_MEMORY_PUBLICATION=false
TELEMETRY_CONSENT_REQUIRED=true
```

The `*_ENABLED=true` adapter flags describe the target architecture. They
do not make any external adapter live — SOAP/HiveMQ/IPFS stay
UNAVAILABLE/UNVERIFIED until Erik supplies endpoints/credentials through
secure entry and live testing passes. No external service is claimed
connected.

## Governing principle

The Avatar visualizes system state; it does not establish system state.

- ALPHA — Sensory: receives authorized inputs and observations.
- BETA — Motor: represents permitted interface actions.
- GAMMA — Memory: maintains compartmentalized continuity.
- DELTA — Spatial: renders the Three.js Avatar, mesh, animation, orb,
  and telemetry overlays.
- EPSILON — Reality Alignment: determines what the system can actually
  verify. EPSILON is built first and is the authoritative observation and
  verification layer.

The six Contra-Generative roles — Generator, Contrarian, Investigator,
Validator, Reconstructor, Archivist — provide a traceable reasoning
process. Every visual state change must originate from an EPSILON-classified
event; an unavailable service must never appear operational merely because
the Avatar is animated.

## EPSILON zero-spoof protocol

All external services initialize as UNVERIFIED.

| Classification | Meaning |
|---|---|
| OBSERVED | A response or event was actually received. |
| VERIFIED | Defined integrity and validation checks passed. |
| INFERRED | Derived from available observations. |
| SIMULATED | Generated for demonstration. |
| PENDING | Awaiting verification or evidence. |
| UNVERIFIED | No successful verification established. |

A service transitions to VERIFIED only after its actual verification
procedure succeeds. Any illustrative CONNECTED value is not an established
live connection. A simulated connection must never display as connected.

## Implementation sequence

1. **EPSILON compartment UI** — fifth compartment in the Cubicle Matrix:
   service status, evidence provenance, verification history, human
   approval indicators.
2. **FreeBSD adapter gateway** — Python REST services, SOAP compatibility,
   MQTT verification, Kubo health checks, isolated FreeBSD rc.d service
   definitions.
3. **3D Avatar state controller** — EPSILON classifications drive Three.js
   animations, visual overlays, orb indicators, and telemetry.
4. **OpenBSD portability preparation** — POSIX-oriented core, documented
   process permissions, separate security-hardening phase.

## Release acceptance criteria

v1.1 is not complete until all of these pass:

- [ ] EPSILON displays all service states without fabricated connections
- [ ] REST endpoints return validated JSON
- [ ] MQTT messages include provenance and timestamps
- [ ] SOAP compatibility independently testable
- [ ] Kubo connectivity and CID integrity independently verified
- [ ] Evidence records include SHA-256 hashes
- [ ] FreeBSD Jail isolation documented and tested
- [ ] Avatar animations distinguish simulated from verified states
- [ ] Human approval remains required for external actions
- [ ] Automated tests pass

## Ground truth at adoption (2026-12-16)

- This repository is already at v1.1.0 with EPSILON integrated; the
  "v1.0 archive not yet modified" line in the originating spec was stale.
- No FreeBSD services or external integrations have been deployed. Jail
  isolation, ZFS Evidence Vault, rc.d definitions, Kubo, HiveMQ, and SOAP
  remain architectural targets, not tested builds.
- License remains MIT unless Erik says otherwise.
