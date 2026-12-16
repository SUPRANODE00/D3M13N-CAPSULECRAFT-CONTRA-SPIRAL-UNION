# MQTT specification (HiveMQ Cloud default)

State: **UNAVAILABLE** until Erik supplies the HiveMQ Cloud broker host and
credentials through secure entry (never in chat, never committed) and the
connection is tested live. No broker address is guessed here.

Topics:
- `capsulecraft/v1/avatar/state` — retained Avatar Cortex state (JSON)
- `capsulecraft/v1/nodes/+/status` — per-node status
- `capsulecraft/v1/telemetry/events` — consent-gated telemetry events only
- `capsulecraft/v1/spiral/results` — spiral cycle results
- `capsulecraft/v1/evidence/updates` — ledger entry hashes (not private memory)

Payloads are JSON with `state` (SIMULATED/LIVE/UNAVAILABLE),
`external_actions_enabled:false`, and provenance hash where applicable.
QoS 1 for results/evidence, QoS 0 for telemetry. TLS required for HiveMQ Cloud.
