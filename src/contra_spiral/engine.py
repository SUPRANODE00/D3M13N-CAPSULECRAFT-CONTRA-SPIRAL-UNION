"""Human-supervised coordination engine (ZENITH-01 role).

Runs one full spiral turn:
GENERATE → CONTRADICT → INVESTIGATE → VALIDATE → RECONSTRUCT → PRESERVE → DISTRIBUTE

PRESERVE writes to the evidence ledger only with explicit human approval.
DISTRIBUTE returns an export string; it never sends anything anywhere.
external_actions_enabled is False and cannot be enabled by this prototype.
"""
from __future__ import annotations
from dataclasses import dataclass, field
from .agents import (GeneratorAgent, ContraAgent, InvestigatorAgent,
                     ValidatorAgent, ReconstructorAgent, PreserverAgent, NODES)
from .ledger import EvidenceLedger

STAGES = ["GENERATE", "CONTRADICT", "INVESTIGATE", "VALIDATE",
          "RECONSTRUCT", "PRESERVE", "DISTRIBUTE"]


@dataclass
class CycleResult:
    proposal: str
    generation: int
    stages: list = field(default_factory=list)
    verdict: str = "UNVERIFIED"
    score: float = 0.0
    preserved: bool = False
    ledger_entry_hash: str | None = None
    external_actions_enabled: bool = False
    state: str = "SIMULATED"

    def to_dict(self):
        return {"proposal": self.proposal, "generation": self.generation,
                "stages": [s.to_dict() if hasattr(s, "to_dict") else s for s in self.stages],
                "verdict": self.verdict, "score": self.score,
                "preserved": self.preserved,
                "ledger_entry_hash": self.ledger_entry_hash,
                "external_actions_enabled": False, "state": self.state}


class SpiralEngine:
    def __init__(self, ledger: EvidenceLedger | None = None):
        self.generator, self.contra = GeneratorAgent(), ContraAgent()
        self.investigator, self.validator = InvestigatorAgent(), ValidatorAgent()
        self.reconstructor, self.preserver = ReconstructorAgent(), PreserverAgent()
        self.ledger = ledger or EvidenceLedger()
        self.generation = 0
        self.nodes = NODES

    def run_cycle(self, proposal: str, evidence=None, human_approved: bool = False) -> CycleResult:
        if not (proposal or "").strip():
            raise ValueError("A proposal is required to start a spiral turn.")
        self.generation += 1
        gen = self.generator.run(proposal)
        contra = self.contra.run(proposal)
        inv = self.investigator.run(proposal, evidence)
        val = self.validator.run(proposal, contra, inv)
        rec = self.reconstructor.run(proposal, contra, val)
        pre = self.preserver.run(proposal, rec, human_approved)
        verdict = val.summary.split("Verdict: ")[-1].split(" (")[0]
        result = CycleResult(proposal=proposal, generation=self.generation,
                             stages=[gen, contra, inv, val, rec, pre],
                             verdict=verdict, score=val.score or 0.0)
        if human_approved:
            entry = self.ledger.append(
                proposal=proposal, verdict=verdict, score=result.score,
                stages=[s.to_dict() for s in result.stages],
                evidence=list(evidence or []), approved_by_human=True)
            result.preserved = True
            result.ledger_entry_hash = entry.entry_hash
        return result

    def distribute(self) -> str:
        """DISTRIBUTE: return the signed ledger export for the human to share."""
        return self.ledger.export_json()

    def spiral_review(self) -> dict:
        """Spiral-learning view: revisit preserved conclusions across generations."""
        entries = self.ledger.entries
        return {"generations_run": self.generation,
                "preserved_entries": len(entries),
                "ledger_verified": self.ledger.verify(),
                "verdicts": [e.verdict for e in entries],
                "mean_score": round(sum(e.score for e in entries) / len(entries), 3) if entries else None,
                "note": "Revisiting prior conclusions is the spiral: outdated or "
                        "contested entries are re-run as new generations, never silently edited."}
