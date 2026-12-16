import json, sys, unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "src"))
from contra_spiral import SpiralEngine, EvidenceLedger, AGENTS, EXTERNAL_ACTIONS_ENABLED
from contra_spiral.agents import ContraAgent, ValidatorAgent, InvestigatorAgent
from contra_spiral.engine import STAGES

PROPOSAL = "A cooperative agent union may improve research quality because independent challenge exposes weak assumptions in 3 of 4 pilot tasks."


class TestAgents(unittest.TestCase):
    def test_six_agents(self):
        self.assertEqual(len(AGENTS), 6)
        self.assertEqual([a.stage for a in AGENTS],
                         ["GENERATE", "CONTRADICT", "INVESTIGATE", "VALIDATE", "RECONSTRUCT", "PRESERVE"])

    def test_contra_flags_absolutes(self):
        r = ContraAgent().run("This always works and is guaranteed proven.")
        self.assertTrue(any("always" in f for f in r.findings))
        self.assertGreater(r.score, 0)

    def test_no_evidence_caps_validation(self):
        inv = InvestigatorAgent().run(PROPOSAL, [])
        val = ValidatorAgent().run(PROPOSAL, ContraAgent().run(PROPOSAL), inv)
        self.assertNotIn("SUPPORTED", val.summary)


class TestEngine(unittest.TestCase):
    def test_full_cycle_unapproved_not_preserved(self):
        e = SpiralEngine()
        r = e.run_cycle(PROPOSAL, evidence=["pilot log"])
        self.assertEqual([s.stage for s in r.stages], STAGES[:6])
        self.assertFalse(r.preserved)
        self.assertEqual(len(e.ledger.entries), 0)
        self.assertFalse(r.external_actions_enabled)

    def test_approved_cycle_preserves_and_distributes(self):
        e = SpiralEngine()
        r = e.run_cycle(PROPOSAL, evidence=["pilot log", "review notes", "test run"],
                        human_approved=True)
        self.assertTrue(r.preserved)
        self.assertTrue(e.ledger.verify())
        exported = json.loads(e.distribute())
        self.assertEqual(len(exported["entries"]), 1)
        self.assertFalse(exported["external_actions_enabled"])

    def test_empty_proposal_rejected(self):
        with self.assertRaises(ValueError):
            SpiralEngine().run_cycle("   ")

    def test_spiral_generations_increment(self):
        e = SpiralEngine()
        e.run_cycle(PROPOSAL, human_approved=True)
        r2 = e.run_cycle(PROPOSAL + " Revisited.", human_approved=True)
        self.assertEqual(r2.generation, 2)
        review = e.spiral_review()
        self.assertEqual(review["preserved_entries"], 2)
        self.assertTrue(review["ledger_verified"])


class TestLedger(unittest.TestCase):
    def test_append_requires_human_approval(self):
        with self.assertRaises(PermissionError):
            EvidenceLedger().append("p", "UNVERIFIED", 0.1, [], approved_by_human=False)

    def test_hash_chain_and_tamper_detection(self):
        led = EvidenceLedger()
        led.append("a", "CONTESTED", 0.5, [], approved_by_human=True)
        led.append("b", "CONTESTED", 0.6, [], approved_by_human=True)
        self.assertTrue(led.verify())
        led.entries[0].proposal = "tampered"
        self.assertFalse(led.verify())

    def test_export_import_roundtrip(self):
        led = EvidenceLedger()
        led.append("a", "CONTESTED", 0.5, [], evidence=["x"], approved_by_human=True)
        restored = EvidenceLedger.import_json(led.export_json())
        self.assertEqual(len(restored.entries), 1)
        self.assertTrue(restored.verify())

    def test_external_actions_disabled(self):
        self.assertFalse(EXTERNAL_ACTIONS_ENABLED)


if __name__ == "__main__":
    unittest.main()

class TestServerHistory(unittest.TestCase):
    def test_sqlite_history_roundtrip(self):
        import tempfile, os
        from contra_spiral.server import History
        with tempfile.TemporaryDirectory() as d:
            h = History(os.path.join(d, "h.db"))
            e = SpiralEngine()
            r = e.run_cycle(PROPOSAL, evidence=["x"], human_approved=True)
            hid = h.record(r.to_dict())
            rows = h.list()
            self.assertEqual(rows[0]["id"], hid)
            self.assertTrue(rows[0]["preserved"])

class TestCompartment(unittest.TestCase):
    def test_avatar_state_safeguards_and_adapters(self):
        from contra_spiral.compartment import avatar_state, SAFEGUARDS
        st = avatar_state()
        self.assertEqual(st["avatar"]["cubicles"], ["ALPHA", "BETA", "GAMMA", "DELTA"])
        self.assertEqual(len(st["reasoning_roles"]), 6)
        self.assertFalse(SAFEGUARDS["external_actions_enabled"])
        self.assertTrue(SAFEGUARDS["human_approval_required"])
        # Unconfigured external adapters are UNAVAILABLE, never claimed live.
        ext = [a for a in st["adapters"] if a["kind"] in ("mqtt", "ipfs", "soap")]
        self.assertTrue(all(a["state"] == "UNAVAILABLE" for a in ext))

    def test_soap_envelope_escapes_payload(self):
        from contra_spiral.compartment import soap_envelope
        env = soap_envelope("RunSpiral", {"x": "<script>"})
        self.assertIn("RunSpiral", env)
        self.assertNotIn("<script>", env)

class TestRealityEpsilon(unittest.TestCase):
    def test_unconfigured_service_never_connected(self):
        from contra_spiral.reality import ServiceRegistry
        reg = ServiceRegistry()
        out = reg.verify("mqtt-hivemq")
        self.assertEqual(out["status"], "UNVERIFIED")
        self.assertIsNone(out["observed_at"])

    def test_status_compartments_and_counts(self):
        from contra_spiral.reality import ServiceRegistry
        st = ServiceRegistry().status()
        self.assertEqual([c["window"] for c in st["compartments"]],
                         ["ALPHA", "BETA", "GAMMA", "DELTA", "EPSILON"])
        self.assertEqual(st["connection_counts"]["CONNECTED"], 0)
        self.assertFalse(st["external_actions_enabled"])

    def test_approval_queue_pending(self):
        from contra_spiral.reality import ServiceRegistry
        reg = ServiceRegistry()
        item = reg.request_approval("publish release")
        self.assertEqual(item["state"], "PENDING")
        self.assertEqual(reg.status()["approval_queue_pending"], 1)

    def test_classification_pending_without_connections(self):
        from contra_spiral.reality import ServiceRegistry, classify_verification
        out = classify_verification("all services live", ServiceRegistry())
        self.assertEqual(out["classification"], "PENDING")
        self.assertIn("mqtt-hivemq", out["unverified"])
