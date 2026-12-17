"""D3M13N CAPSULECRAFT — Contra-Generative Spiral Union v1.0.

A human-supervised, rule-based prototype. The six agents are deterministic
local functions labelled SIMULATED: no LLM, no network, no external actions.
external_actions_enabled = False throughout.
"""
from .agents import AGENTS, AgentResult
from .engine import SpiralEngine, CycleResult
from .ledger import EvidenceLedger, LedgerEntry
from .drie import DualRotationalEngine, RotationalNode

__version__ = "1.3.0"
EXTERNAL_ACTIONS_ENABLED = False
__all__ = ["AGENTS", "AgentResult", "SpiralEngine", "CycleResult",
           "EvidenceLedger", "LedgerEntry", "DualRotationalEngine", "RotationalNode", "__version__", "EXTERNAL_ACTIONS_ENABLED"]
