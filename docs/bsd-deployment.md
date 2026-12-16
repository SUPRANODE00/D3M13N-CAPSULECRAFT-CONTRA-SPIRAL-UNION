# BSD deployment — FreeBSD first

Attribution: Erik Ivan Rivera, DBA D3M13N 𖤐 CAPSULECRAFT

Revised v1.1 baseline, adopted 2026-12-16: **FreeBSD first**;
**OpenBSD is Phase 2 hardening**. This supersedes the earlier same-day
decision to target FreeBSD and OpenBSD simultaneously from the first
release. Full baseline: `docs/reality-alignment-v1.1-baseline.md`.

(The project license remains MIT; if Erik meant a BSD license instead, say
so and LICENSE changes — nothing is silently relicensed.)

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

Configuration:

```
BSD_DEPLOYMENT_TARGET=FREEBSD_COMPATIBLE
OPENBSD_SUPPORT=PHASE_2
EVIDENCE_VAULT_BACKEND=ZFS
ADAPTER_ISOLATION=FREEBSD_JAILS
```

## Status — architectural targets, not deployed

No FreeBSD services or external integrations have been deployed. Jail
isolation, the ZFS Evidence Vault, rc.d service definitions, Kubo, HiveMQ
MQTT, and SOAP are architectural targets, not tested builds. All external
services initialize UNVERIFIED (EPSILON zero-spoof); nothing here claims a
connected external service.

## Local run (works today, any POSIX host)

```sh
# FreeBSD
pkg install python311 git
git clone https://github.com/SUPRANODE00/D3M13N-CAPSULECRAFT-CONTRA-SPIRAL-UNION
cd D3M13N-CAPSULECRAFT-CONTRA-SPIRAL-UNION
python3.11 -m unittest discover -s tests -v
PYTHONPATH=src python3.11 -m contra_spiral.server --host 127.0.0.1 --port 8765
```

The package is stdlib-only Python ≥3.10, so no compiled dependencies block
BSD. Run under a dedicated unprivileged user; keep the API on localhost or
behind your own authenticated reverse proxy. `external_actions_enabled=false`,
human approval required.

## Implementation sequence

1. EPSILON compartment UI — fifth compartment, service status, evidence
   provenance, verification history, human-approval indicators.
2. FreeBSD adapter gateway — Python REST, SOAP compatibility, MQTT
   verification, Kubo health checks, isolated FreeBSD rc.d definitions.
3. 3D Avatar state controller — EPSILON classifications drive Three.js
   animation, overlays, orb, telemetry.
4. OpenBSD portability preparation — POSIX-oriented core, documented
   process permissions, separate hardening phase.
