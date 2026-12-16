"""EPSILON // REALITY ALIGNMENT — authoritative observation & verification.

The Avatar visualizes, the Cortex reasons, EPSILON establishes what the
infrastructure can actually prove. A simulated connection must never display
as CONNECTED: services start UNVERIFIED and only a real successful probe of
a configured endpoint earns CONNECTED. Classifications distinguish OBSERVED /
VERIFIED / INFERRED / SIMULATED / PENDING so a visualization is never
mistaken for a real-world event.
"""
from __future__ import annotations
import hashlib, json, time, urllib.request, urllib.error
from dataclasses import dataclass, field

CONNECTION_STATES = ["CONNECTED", "DEGRADED", "DISCONNECTED", "UNVERIFIED"]
CLASSIFICATIONS = ["OBSERVED", "VERIFIED", "INFERRED", "SIMULATED", "PENDING"]

COMPARTMENTS = [
    {"window": "ALPHA", "name": "Sensory", "responsibility": "Authorized inputs and event reception"},
    {"window": "BETA", "name": "Motor", "responsibility": "Approved interface actions"},
    {"window": "GAMMA", "name": "Memory", "responsibility": "Persistent, compartmentalized records"},
    {"window": "DELTA", "name": "Spatial", "responsibility": "Avatar, environment, and node visualization"},
    {"window": "EPSILON", "name": "Reality Alignment",
     "responsibility": "Actual server state, evidence, and service verification"},
]

REALITY_MQTT_TOPICS = [
    "capsulecraft/v1/reality/server/status",
    "capsulecraft/v1/reality/services/+/status",
    "capsulecraft/v1/reality/verification/events",
    "capsulecraft/v1/avatar/state",
    "capsulecraft/v1/nodes/+/status",
    "capsulecraft/v1/evidence/updates",
]

CONFIG_DEFAULTS = {
    "PROJECT_NAME": "D3M13N_CAPSULECRAFT", "PROJECT_VERSION": "1.1.0",
    "AVATAR_ENABLED": "true", "REALITY_ALIGNMENT_ENABLED": "true",
    "REALITY_ALIGNMENT_COMPARTMENT": "EPSILON",
    "REST_API_ENABLED": "true", "SOAP_GATEWAY_ENABLED": "true",
    "IPFS_KUBO_ENABLED": "true", "MQTT_ENABLED": "true",
    "BSD_DEPLOYMENT_TARGET": "FREEBSD_COMPATIBLE",
    "SDK_JAVASCRIPT_ENABLED": "true", "SDK_PYTHON_ENABLED": "true",
    "ANDROID_CLIENT_ENABLED": "true",
    "EXTERNAL_ACTIONS_ENABLED": "false", "HUMAN_APPROVAL_REQUIRED": "true",
    "PRIVATE_MEMORY_PUBLICATION": "false", "TELEMETRY_CONSENT_REQUIRED": "true",
}


@dataclass
class Service:
    service: str
    kind: str
    endpoint: str = ""           # blank = not configured, never guessed
    status: str = "UNVERIFIED"
    observed_at: float | None = None
    verification_id: str | None = None
    detail: str = "No successful verification has occurred."

    def to_dict(self):
        return {"system": "D3M13N-CAPSULECRAFT", "compartment": "EPSILON",
                "service": self.service, "kind": self.kind,
                "endpoint_configured": bool(self.endpoint),
                "status": self.status, "observed_at": self.observed_at,
                "verification_id": self.verification_id,
                "source": "service-registry", "detail": self.detail,
                "classification": ("OBSERVED" if self.status in ("CONNECTED", "DEGRADED")
                                   else "PENDING")}


class ServiceRegistry:
    """Replaceable adapters behind one registry; Avatar never hard-codes a service."""

    def __init__(self):
        self.services = {s.service: s for s in [
            Service("rest-api", "rest", "http://127.0.0.1:8765/health"),
            Service("soap-gateway", "soap"),
            Service("ipfs-kubo", "ipfs"),
            Service("mqtt-hivemq", "mqtt"),
            Service("sdk-javascript", "sdk"),
            Service("sdk-python", "sdk"),
            Service("android-client", "apk"),
            Service("database-sqlite", "database"),
            Service("evidence-vault", "evidence"),
        ]}
        self.events: list[dict] = []
        self.approval_queue: list[dict] = []
        self.audit_log: list[dict] = []

    def audit(self, actor, action, detail=""):
        entry = {"at": time.time(), "actor": actor, "action": action, "detail": detail}
        self.audit_log.append(entry)
        return entry

    def verify(self, service_name: str, timeout=3.0) -> dict:
        """Probe a configured HTTP endpoint for real; unconfigured stays UNVERIFIED."""
        svc = self.services.get(service_name)
        if svc is None:
            return {"error": f"unknown service {service_name}", "status": "UNVERIFIED"}
        if not svc.endpoint:
            svc.status, svc.detail = "UNVERIFIED", "Endpoint not configured; nothing to verify."
            self.audit("verification-engine", "verify", f"{service_name}: UNVERIFIED (unconfigured)")
            return svc.to_dict()
        try:
            with urllib.request.urlopen(svc.endpoint, timeout=timeout) as r:
                ok = 200 <= r.status < 300
                svc.status = "CONNECTED" if ok else "DEGRADED"
                svc.detail = f"HTTP {r.status} from configured endpoint."
        except urllib.error.HTTPError as e:
            svc.status, svc.detail = "DEGRADED", f"Service responded with HTTP {e.code}."
        except Exception as e:  # unreachable
            svc.status, svc.detail = "DISCONNECTED", f"Could not be reached: {type(e).__name__}."
        svc.observed_at = time.time()
        svc.verification_id = hashlib.sha256(
            f"{svc.service}:{svc.observed_at}:{svc.status}".encode()).hexdigest()[:16]
        event = {"at": svc.observed_at, "service": svc.service, "status": svc.status,
                 "verification_id": svc.verification_id,
                 "classification": svc.to_dict()["classification"]}
        self.events.append(event)
        self.audit("verification-engine", "verify", f"{service_name}: {svc.status}")
        return svc.to_dict()

    def verify_all_configured(self):
        return [self.verify(n) for n, s in self.services.items() if s.endpoint]

    def status(self, engine=None) -> dict:
        services = [s.to_dict() for s in self.services.values()]
        counts = {st: sum(1 for s in services if s["status"] == st) for st in CONNECTION_STATES}
        return {
            "system": "D3M13N-CAPSULECRAFT", "version": "1.1.0",
            "compartment": "EPSILON // REALITY ALIGNMENT",
            "principle": "Distinguish what is visualized, calculated, received, and verified.",
            "connection_counts": counts,
            "services": services,
            "compartments": COMPARTMENTS,
            "mqtt_topics": REALITY_MQTT_TOPICS,
            "classifications": CLASSIFICATIONS,
            "approval_queue_pending": len([a for a in self.approval_queue if a["state"] == "PENDING"]),
            "generation": getattr(engine, "generation", 0),
            "config": CONFIG_DEFAULTS,
            "external_actions_enabled": False,
            "human_approval_required": True,
        }

    def request_approval(self, action: str, requested_by: str = "operator") -> dict:
        item = {"id": len(self.approval_queue), "action": action,
                "requested_by": requested_by, "state": "PENDING",
                "classification": "PENDING", "at": time.time()}
        self.approval_queue.append(item)
        self.audit(requested_by, "approval_request", action)
        return item


def classify_verification(proposal: str, registry: ServiceRegistry) -> dict:
    """Six roles inside EPSILON, producing a classified state representation."""
    services = [s.to_dict() for s in registry.services.values()]
    connected = [s["service"] for s in services if s["status"] == "CONNECTED"]
    unverified = [s["service"] for s in services if s["status"] == "UNVERIFIED"]
    return {
        "proposal": proposal,
        "roles": {
            "Generator": "Proposed system state recorded.",
            "Contrarian": f"{len(unverified)} service(s) unverified — claims about them are challenged.",
            "Investigator": f"Registry checked: {len(services)} services, {len(connected)} connected.",
            "Validator": "Only CONNECTED services count as observed; simulated never displays as connected.",
            "Reconstructor": "Most defensible state: " + (
                f"connected={connected}, unverified={unverified}"),
            "Archivist": "Result preserved with provenance when human-approved.",
        },
        "classification": "VERIFIED" if connected and not unverified else
                          "INFERRED" if connected else "PENDING",
        "connected": connected, "unverified": unverified,
    }
