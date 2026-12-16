"""capsulecraft-python SDK v1.0 — stdlib only, local API by default."""
import json, urllib.request


class CapsulecraftClient:
    def __init__(self, base_url="http://127.0.0.1:8765"):
        self.base_url = base_url.rstrip("/")

    def _get(self, path):
        with urllib.request.urlopen(self.base_url + path) as r:
            return json.loads(r.read())

    def _post(self, path, body):
        req = urllib.request.Request(self.base_url + path,
            data=json.dumps(body).encode(),
            headers={"Content-Type": "application/json"}, method="POST")
        with urllib.request.urlopen(req) as r:
            return json.loads(r.read())

    def health(self): return self._get("/health")
    def avatar_state(self): return self._get("/api/v1/avatar/state")
    def nodes(self): return self._get("/api/v1/nodes")
    def run_spiral(self, proposal, evidence=None, human_approved=False):
        return self._post("/api/v1/spiral/run",
                          {"proposal": proposal, "evidence": evidence or [],
                           "human_approved": human_approved})
    def record_memory(self, record, human_approved=False):
        return self._post("/api/v1/memory/record",
                          {"record": record, "human_approved": human_approved})
    def evidence(self, entry_id): return self._get(f"/api/v1/evidence/{entry_id}")
