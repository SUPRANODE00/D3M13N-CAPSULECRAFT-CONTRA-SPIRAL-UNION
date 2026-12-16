// capsulecraft-js SDK v1.0 — Contra-Generative Spiral Union
// Defaults to the local API. No endpoint is guessed; pass baseUrl explicitly
// for a separately hosted backend you control. external_actions_enabled=false.
export class CapsulecraftClient {
  constructor(baseUrl = "http://127.0.0.1:8765") { this.baseUrl = baseUrl.replace(/\/$/, ""); }
  async _get(path) { const r = await fetch(this.baseUrl + path); if (!r.ok) throw new Error(r.status); return r.json(); }
  async _post(path, body) {
    const r = await fetch(this.baseUrl + path, { method: "POST",
      headers: { "Content-Type": "application/json" }, body: JSON.stringify(body) });
    if (!r.ok) throw new Error(r.status); return r.json();
  }
  health() { return this._get("/health"); }
  avatarState() { return this._get("/api/v1/avatar/state"); }
  nodes() { return this._get("/api/v1/nodes"); }
  runSpiral(proposal, evidence = [], humanApproved = false) {
    return this._post("/api/v1/spiral/run",
      { proposal, evidence, human_approved: humanApproved });
  }
  recordMemory(record, humanApproved = false) {
    return this._post("/api/v1/memory/record", { record, human_approved: humanApproved });
  }
  evidence(id) { return this._get(`/api/v1/evidence/${encodeURIComponent(id)}`); }
}
export const MQTT_TOPICS = [
  "capsulecraft/v1/avatar/state", "capsulecraft/v1/nodes/+/status",
  "capsulecraft/v1/telemetry/events", "capsulecraft/v1/spiral/results",
  "capsulecraft/v1/evidence/updates"];
