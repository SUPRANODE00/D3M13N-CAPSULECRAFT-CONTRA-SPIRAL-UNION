# Architecture — v1.0

- `src/contra_spiral/agents.py` — six deterministic, independently testable
  agents (SIMULATED; no LLM/network). Each returns structured findings + score.
- `src/contra_spiral/engine.py` — human-supervised coordinator (ZENITH-01
  role). Runs GENERATE→…→PRESERVE; PRESERVE only with `human_approved=True`;
  DISTRIBUTE returns the ledger export string and sends nothing.
- `src/contra_spiral/ledger.py` — append-only SHA-256 hash-chained evidence
  ledger; `verify()` detects tampering; JSON export/import.
- `src/contra_spiral/server.py` — local-only stdlib HTTP API + SQLite cycle
  history (127.0.0.1 default). GitHub Pages cannot host this; Pages serves
  only the static `index.html` browser demonstration, which mirrors the same
  cycle client-side with an in-tab hash-chained ledger.
- `index.html` — dark Capsulecraft dashboard, responsive, interactive spiral
  interface, six-role demonstration, node registry, potentials, roadmap, tiers.
- `.github/workflows/pages.yml` — GitHub Actions Pages deployment.
  `.github/workflows/tests.yml` — automated Python testing on push/PR.

Boundaries: `external_actions_enabled=false` everywhere; no credentials, keys,
or device identifiers in the repository; simulated material labelled
SIMULATED; agent agreement is never presented as proof.
