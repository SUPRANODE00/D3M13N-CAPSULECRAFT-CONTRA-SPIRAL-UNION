"""Reality Alignment Server Compartment-Window.

Unifies the Cubicle Matrix HD Avatar (head-model, cortex, memory rings,
cubicles ALPHA–DELTA, orb, three camera modes) with the Contra-Generative
Spiral Union (six reasoning roles). Every external integration — REST beyond
localhost, SOAP, MQTT/HiveMQ, IPFS Kubo — is a configured adapter that stays
UNAVAILABLE until Erik supplies endpoints/credentials through secure entry
and it is tested against the actual service. A visual simulation is never
evidence of a live connection.

Safeguards (standing):
    external_actions_enabled = False
    human_approval_required = True
    unauthorized_device_control = "prohibited"
    private_memory_publication = "prohibited"
    telemetry_consent_required = True
"""
from __future__ import annotations
from dataclasses import dataclass, field

SAFEGUARDS = {
    "external_actions_enabled": False,
    "human_approval_required": True,
    "unauthorized_device_control": "prohibited",
    "private_memory_publication": "prohibited",
    "telemetry_consent_required": True,
}

CORTEX_COMPONENTS = [
    {"component": "Avatar Head", "function": "Visual representation of the intelligence"},
    {"component": "Cortex Core", "function": "Contra-generative reasoning engine"},
    {"component": "Memory Rings", "function": "Compartmentalized continuity"},
    {"component": "Sensory Node", "function": "Authorized input and event processing"},
    {"component": "Motor Node", "function": "User-approved interface actions"},
    {"component": "Spatial Node", "function": "3D environment and orb navigation"},
    {"component": "Orb", "function": "Distributed node visualization"},
    {"component": "Evidence Vault", "function": "Verifiable records and provenance"},
]

REASONING_ROLES = ["Generator", "Contrarian", "Investigator", "Validator",
                   "Reconstructor", "Archivist"]
CUBICLES = ["ALPHA", "BETA", "GAMMA", "DELTA"]
CAMERA_MODES = ["POV visor", "Follow", "Omni orb"]

MQTT_TOPICS = [
    "capsulecraft/v1/avatar/state",
    "capsulecraft/v1/nodes/+/status",
    "capsulecraft/v1/telemetry/events",
    "capsulecraft/v1/spiral/results",
    "capsulecraft/v1/evidence/updates",
]


@dataclass
class AdapterConfig:
    """An external integration slot. Blank endpoint = UNAVAILABLE, never guessed."""
    name: str
    kind: str
    endpoint: str = ""
    enabled: bool = False
    tested_live: bool = False
    notes: str = ""

    @property
    def state(self) -> str:
        if self.enabled and self.endpoint and self.tested_live:
            return "LIVE (tested)"
        if self.endpoint:
            return "CONFIGURED — UNVERIFIED"
        return "UNAVAILABLE"

    def to_dict(self):
        return {"name": self.name, "kind": self.kind, "endpoint": self.endpoint,
                "enabled": self.enabled, "tested_live": self.tested_live,
                "state": self.state, "notes": self.notes}


def default_adapters() -> list[AdapterConfig]:
    return [
        AdapterConfig("REST API (local)", "rest", "http://127.0.0.1:8765", True, False,
                      "Local server in this repo; not a public endpoint."),
        AdapterConfig("SOAP compatibility gateway", "soap", "", False, False,
                      "Separate adapter + WSDL (docs/soap.wsdl); legacy enterprise only."),
        AdapterConfig("HiveMQ Cloud MQTT", "mqtt", "", False, False,
                      "Erik supplies broker host/credentials via secure entry; topics in docs/mqtt.md."),
        AdapterConfig("IPFS Kubo", "ipfs", "", False, False,
                      "CIDs for approved public artifacts only; private memory publication prohibited."),
        AdapterConfig("Android APK (TWA wrapper)", "apk", "", False, False,
                      "Wraps the Avatar web interface; build steps in docs/android-apk.md."),
        AdapterConfig("BSD deployment target", "bsd", "", False, False,
                      "FreeBSD/OpenBSD-compatible install (docs/bsd-deployment.md). "
                      "Project license remains MIT unless Erik chooses a BSD license."),
    ]


def avatar_state(engine=None) -> dict:
    return {
        "compartment": "Reality Alignment Server Compartment-Window",
        "state": "SIMULATED",
        "avatar": {"head_model": "Capsulecraft Avatar Cortex",
                   "camera_modes": CAMERA_MODES, "cubicles": CUBICLES,
                   "components": CORTEX_COMPONENTS},
        "reasoning_roles": REASONING_ROLES,
        "generation": getattr(engine, "generation", 0),
        "adapters": [a.to_dict() for a in default_adapters()],
        "mqtt_topics": MQTT_TOPICS,
        "safeguards": SAFEGUARDS,
    }


def soap_envelope(operation: str, payload: dict) -> str:
    """Build a SOAP 1.1 envelope for the compatibility gateway (not sent)."""
    import html, json
    body = html.escape(json.dumps(payload))
    return ('<?xml version="1.0" encoding="UTF-8"?>'
            '<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/" '
            'xmlns:cap="urn:d3m13n:capsulecraft:spiral:v1">'
            f"<soap:Body><cap:{operation}><cap:payload>{body}</cap:payload>"
            f"</cap:{operation}></soap:Body></soap:Envelope>")
