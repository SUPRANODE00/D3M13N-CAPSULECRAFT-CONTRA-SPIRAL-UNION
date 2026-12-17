"""DRIE v1.0 — Dual-Rotational Intelligence Engine (SIMULATED).

Function inside the complex bot-head of the human-avatar model:
clockwise (Gen01 root) and counter-clockwise (Gen02) rotational signal
models, reciprocal integration/feedback, node identity + generation
lineage, measurable phase relationships, JSON node-state records.

Boundaries: physical actuation, unauthorized device access, RF
interference and automatic deployment are DISABLED.
external_actions_enabled = False. Nothing is transmitted.
"""
from __future__ import annotations

import json
import math
from dataclasses import dataclass, field

EXTERNAL_ACTIONS_ENABLED = False
PHYSICAL_ACTUATION_ENABLED = False
RF_INTERFERENCE_ENABLED = False
AUTO_DEPLOYMENT_ENABLED = False


@dataclass
class RotationalNode:
    node_id: str
    generation: int
    direction: int  # +1 clockwise, -1 counter-clockwise
    parent_id: str | None = None
    frequency_hz: float = 0.25
    amplitude: float = 1.0
    phase_rad: float = 0.0

    def signal(self, t: float) -> float:
        return self.amplitude * math.sin(
            self.direction * 2 * math.pi * self.frequency_hz * t + self.phase_rad)

    def angle_rad(self, t: float) -> float:
        return (self.direction * 2 * math.pi * self.frequency_hz * t
                + self.phase_rad) % (2 * math.pi)


@dataclass
class DualRotationalEngine:
    """Gen01 root (CW) + Gen02 counter-rotating node (CCW)."""
    coupling: float = 0.35  # reciprocal feedback gain, 0..1
    nodes: list = field(default_factory=list)

    def __post_init__(self):
        if not self.nodes:
            self.nodes = [
                RotationalNode("DRIE-G01-ROOT", 1, +1, None, 0.25, 1.0, 0.0),
                RotationalNode("DRIE-G02-COUNTER", 2, -1, "DRIE-G01-ROOT",
                               0.25, 0.85, math.pi / 2),
            ]

    def lineage(self) -> list:
        return [{"node_id": n.node_id, "generation": n.generation,
                 "direction": "CW" if n.direction > 0 else "CCW",
                 "parent_id": n.parent_id} for n in self.nodes]

    def step(self, t: float) -> dict:
        root, counter = self.nodes[0], self.nodes[1]
        s_root, s_counter = root.signal(t), counter.signal(t)
        # Reciprocal integration: each node's output feeds the other.
        integrated_root = s_root + self.coupling * s_counter
        integrated_counter = s_counter + self.coupling * s_root
        phase_delta = (root.angle_rad(t) - counter.angle_rad(t)) % (2 * math.pi)
        coherence = abs(math.cos(phase_delta))  # measurable phase relationship
        return {
            "engine": "DRIE v1.0",
            "state": "SIMULATED",
            "t": round(t, 6),
            "nodes": [
                {"node_id": root.node_id, "generation": 1, "direction": "CW",
                 "signal": round(s_root, 6),
                 "integrated": round(integrated_root, 6),
                 "angle_deg": round(math.degrees(root.angle_rad(t)), 3)},
                {"node_id": counter.node_id, "generation": 2, "direction": "CCW",
                 "parent_id": root.node_id,
                 "signal": round(s_counter, 6),
                 "integrated": round(integrated_counter, 6),
                 "angle_deg": round(math.degrees(counter.angle_rad(t)), 3)},
            ],
            "phase_delta_deg": round(math.degrees(phase_delta), 3),
            "coherence": round(coherence, 6),
            "reciprocal_feedback_gain": self.coupling,
            "external_actions_enabled": EXTERNAL_ACTIONS_ENABLED,
            "physical_actuation_enabled": PHYSICAL_ACTUATION_ENABLED,
            "rf_interference_enabled": RF_INTERFERENCE_ENABLED,
            "auto_deployment_enabled": AUTO_DEPLOYMENT_ENABLED,
        }

    def telemetry_json(self, steps: int = 8, dt: float = 0.25) -> str:
        return json.dumps(
            {"lineage": self.lineage(),
             "records": [self.step(i * dt) for i in range(steps)]},
            indent=2)
