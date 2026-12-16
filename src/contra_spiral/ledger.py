"""Shared evidence ledger: append-only, hash-chained, exportable.

Each entry commits to the previous entry's SHA-256 hash, so tampering with
any earlier record breaks verification. The ledger is local data; exporting
it (DISTRIBUTE) is a file the human chooses to share — nothing is sent.
"""
from __future__ import annotations
import hashlib, json, time
from dataclasses import dataclass, field, asdict

GENESIS = "0" * 64


def _hash(payload: dict) -> str:
    canonical = json.dumps(payload, sort_keys=True, separators=(",", ":"), ensure_ascii=False)
    return hashlib.sha256(canonical.encode("utf-8")).hexdigest()


@dataclass
class LedgerEntry:
    index: int
    timestamp_utc: float
    proposal: str
    verdict: str
    score: float
    stages: list
    evidence: list = field(default_factory=list)
    approved_by_human: bool = False
    prev_hash: str = GENESIS
    entry_hash: str = ""

    def compute_hash(self) -> str:
        d = asdict(self); d.pop("entry_hash")
        return _hash(d)

    def to_dict(self):
        return asdict(self)


class EvidenceLedger:
    def __init__(self):
        self.entries: list[LedgerEntry] = []

    def append(self, proposal, verdict, score, stages, evidence=None,
               approved_by_human=False) -> LedgerEntry:
        if not approved_by_human:
            raise PermissionError(
                "Human authorization required: consequential preservation "
                "needs explicit human approval (approved_by_human=True).")
        prev = self.entries[-1].entry_hash if self.entries else GENESIS
        entry = LedgerEntry(index=len(self.entries), timestamp_utc=time.time(),
                            proposal=proposal, verdict=verdict, score=score,
                            stages=stages, evidence=list(evidence or []),
                            approved_by_human=True, prev_hash=prev)
        entry.entry_hash = entry.compute_hash()
        self.entries.append(entry)
        return entry

    def verify(self) -> bool:
        prev = GENESIS
        for i, e in enumerate(self.entries):
            if e.index != i or e.prev_hash != prev or e.entry_hash != e.compute_hash():
                return False
            prev = e.entry_hash
        return True

    def export_json(self) -> str:
        return json.dumps({"ledger": "contra-spiral-evidence-ledger",
                           "version": "1.0.0", "external_actions_enabled": False,
                           "verified": self.verify(),
                           "entries": [e.to_dict() for e in self.entries]},
                          indent=2, ensure_ascii=False)

    @classmethod
    def import_json(cls, text: str) -> "EvidenceLedger":
        data = json.loads(text)
        ledger = cls()
        for raw in data.get("entries", []):
            ledger.entries.append(LedgerEntry(**raw))
        if not ledger.verify():
            raise ValueError("Ledger verification failed: hash chain is broken.")
        return ledger
