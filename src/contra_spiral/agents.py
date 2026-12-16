"""Six independently functioning prototype agents.

Each agent is a deterministic, rule-based local function (SIMULATED agent):
it takes structured input, returns structured output, and can be run and
tested on its own. No agent calls a network, an LLM, or any external service.
Agreement between agents is never treated as proof; evidence and independent
testing remain authoritative.
"""
from __future__ import annotations
import re
from dataclasses import dataclass, field, asdict

ABSOLUTE_WORDS = ("always", "never", "all", "none", "guaranteed", "proven",
                  "impossible", "everyone", "no one", "certainly")
HEDGE_WORDS = ("may", "might", "could", "estimate", "approximately", "likely")


@dataclass
class AgentResult:
    agent: str
    node: str
    stage: str
    summary: str
    findings: list = field(default_factory=list)
    score: float | None = None
    state: str = "SIMULATED"

    def to_dict(self):
        return asdict(self)


def _words(text):
    return re.findall(r"[A-Za-z0-9']+", (text or "").lower())


class GeneratorAgent:
    """GENERATE — produce an initial structured solution from a proposal."""
    name, node, stage = "Generator", "SOLAR-02", "GENERATE"

    def run(self, proposal: str) -> AgentResult:
        proposal = (proposal or "").strip()
        claims = [s.strip() for s in re.split(r"[.;\n]", proposal) if s.strip()]
        findings = [f"Claim {i+1}: {c}" for i, c in enumerate(claims)] or ["No claim supplied."]
        return AgentResult(self.name, self.node, self.stage,
                           f"Structured {len(claims)} claim(s) from the proposal.",
                           findings, score=1.0 if claims else 0.0)


class ContraAgent:
    """CONTRADICT — challenge assumptions and identify weaknesses."""
    name, node, stage = "Contra", "ORACLE-05", "CONTRADICT"

    def run(self, proposal: str) -> AgentResult:
        text = (proposal or "").lower()
        findings = []
        for w in ABSOLUTE_WORDS:
            if re.search(rf"\b{re.escape(w)}\b", text):
                findings.append(f"Absolute term '{w}' — demand the boundary conditions.")
        if not any(h in text for h in HEDGE_WORDS):
            findings.append("No uncertainty language — confidence may be overstated.")
        if not re.search(r"\d", text):
            findings.append("No measurable quantity — ask what would count as success/failure.")
        if "because" not in text and "evidence" not in text:
            findings.append("No stated reasoning or evidence — provenance is missing.")
        if not findings:
            findings.append("No surface weakness found; deeper domain review still required.")
        severity = min(1.0, 0.25 * len(findings))
        return AgentResult(self.name, self.node, self.stage,
                           f"Raised {len(findings)} challenge(s).", findings, score=severity)


class InvestigatorAgent:
    """INVESTIGATE — assess the evidence supplied with the proposal."""
    name, node, stage = "Investigator", "MANDALA-03", "INVESTIGATE"

    def run(self, proposal: str, evidence=None) -> AgentResult:
        evidence = [e for e in (evidence or []) if str(e).strip()]
        findings = [f"Evidence item {i+1}: {e}" for i, e in enumerate(evidence)]
        if not evidence:
            findings.append("No evidence supplied — result cannot rise above UNVERIFIED.")
        score = min(1.0, 0.34 * len(evidence))
        return AgentResult(self.name, self.node, self.stage,
                           f"{len(evidence)} evidence item(s) on record.", findings, score=score)


class ValidatorAgent:
    """VALIDATE — test accuracy/reliability signals; never certifies truth."""
    name, node, stage = "Validator", "AXIS-04", "VALIDATE"

    def run(self, proposal: str, contra: AgentResult, investigation: AgentResult) -> AgentResult:
        words = _words(proposal)
        specificity = min(1.0, len(set(words)) / 40.0) if words else 0.0
        score = round(max(0.0, min(1.0,
            0.45 * (investigation.score or 0) + 0.35 * specificity
            + 0.20 * (1.0 - (contra.score or 0)))), 3)
        verdict = ("SUPPORTED (provisional)" if score >= 0.65 else
                   "CONTESTED" if score >= 0.35 else "UNVERIFIED")
        findings = [f"Specificity signal: {specificity:.2f}",
                    f"Evidence signal: {investigation.score or 0:.2f}",
                    f"Challenge severity: {contra.score or 0:.2f}",
                    "Agent agreement alone is not proof; independent testing remains authoritative."]
        return AgentResult(self.name, self.node, self.stage,
                           f"Verdict: {verdict} (score {score}).", findings, score=score)


class ReconstructorAgent:
    """RECONSTRUCT — produce an improved, bounded version of the proposal."""
    name, node, stage = "Reconstructor", "ATLAS-06", "RECONSTRUCT"

    def run(self, proposal: str, contra: AgentResult, validation: AgentResult) -> AgentResult:
        base = (proposal or "").strip().rstrip(".")
        improved = (f"{base}. Bounded form: this holds under stated conditions, "
                    f"with uncertainty acknowledged, a measurable success criterion, "
                    f"and evidence attached before reliance.")
        findings = [f"Addressed {len(contra.findings)} challenge(s) as explicit conditions.",
                    f"Carries validation state forward: {validation.summary}"]
        return AgentResult(self.name, self.node, self.stage,
                           "Reconstructed proposal with explicit bounds.",
                           findings + [improved], score=validation.score)


class PreserverAgent:
    """PRESERVE — prepare the verified result and provenance for the ledger.

    Preservation itself is gated by human approval in the engine; this agent
    only prepares the record. DISTRIBUTE is the ledger export step.
    """
    name, node, stage = "Preserver", "EVIDENCE-07", "PRESERVE"

    def run(self, proposal: str, reconstruction: AgentResult, approved: bool) -> AgentResult:
        state = "APPROVED_FOR_LEDGER" if approved else "PENDING_HUMAN_APPROVAL"
        return AgentResult(self.name, self.node, self.stage,
                           f"Record prepared: {state}.",
                           ["Provenance: proposal, challenges, evidence, validation, reconstruction.",
                            "Distribution = signed ledger export; no external send is performed."],
                           score=1.0 if approved else 0.0, state=state)


AGENTS = [GeneratorAgent(), ContraAgent(), InvestigatorAgent(),
          ValidatorAgent(), ReconstructorAgent(), PreserverAgent()]

# Distributed-union node registry from the founding specification.
NODES = [
    {"node": "ZENITH-01", "responsibility": "Strategic coordination (human-supervised)"},
    {"node": "SOLAR-02", "responsibility": "Research and discovery — Generator"},
    {"node": "MANDALA-03", "responsibility": "Knowledge organization — Investigator"},
    {"node": "AXIS-04", "responsibility": "Mathematical validation — Validator"},
    {"node": "ORACLE-05", "responsibility": "Evidence assessment — Contra"},
    {"node": "ATLAS-06", "responsibility": "Infrastructure modeling — Reconstructor"},
    {"node": "EVIDENCE-07", "responsibility": "Provenance and audit records — Preserver"},
]
