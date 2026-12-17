import json
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "src"))
from contra_spiral.drie import DualRotationalEngine  # noqa: E402


class TestDRIE(unittest.TestCase):
    def setUp(self):
        self.engine = DualRotationalEngine()

    def test_gen01_root_cw_gen02_counter_ccw(self):
        lin = self.engine.lineage()
        self.assertEqual(lin[0]["generation"], 1)
        self.assertEqual(lin[0]["direction"], "CW")
        self.assertIsNone(lin[0]["parent_id"])
        self.assertEqual(lin[1]["generation"], 2)
        self.assertEqual(lin[1]["direction"], "CCW")
        self.assertEqual(lin[1]["parent_id"], lin[0]["node_id"])

    def test_counter_rotation_opposite_angles(self):
        a = self.engine.step(0.5)["nodes"]
        b = self.engine.step(1.0)["nodes"]
        self.assertGreater(b[0]["angle_deg"], a[0]["angle_deg"])  # CW advances
        # CCW node angle moves the other way modulo wrap: signal phase differs
        self.assertNotEqual(a[1]["signal"], b[1]["signal"])

    def test_reciprocal_feedback_changes_output(self):
        plain = DualRotationalEngine(coupling=0.0).step(0.7)
        coupled = DualRotationalEngine(coupling=0.35).step(0.7)
        self.assertNotEqual(plain["nodes"][0]["integrated"],
                            coupled["nodes"][0]["integrated"])
        self.assertEqual(plain["nodes"][0]["integrated"],
                         plain["nodes"][0]["signal"])

    def test_phase_coherence_bounded(self):
        for i in range(20):
            rec = self.engine.step(i * 0.13)
            self.assertGreaterEqual(rec["coherence"], 0.0)
            self.assertLessEqual(rec["coherence"], 1.0)
            self.assertGreaterEqual(rec["phase_delta_deg"], 0.0)
            self.assertLess(rec["phase_delta_deg"], 360.0)

    def test_boundaries_disabled_and_json(self):
        rec = self.engine.step(0.0)
        self.assertFalse(rec["external_actions_enabled"])
        self.assertFalse(rec["physical_actuation_enabled"])
        self.assertFalse(rec["rf_interference_enabled"])
        self.assertFalse(rec["auto_deployment_enabled"])
        data = json.loads(self.engine.telemetry_json(steps=4))
        self.assertEqual(len(data["records"]), 4)
        self.assertEqual(len(data["lineage"]), 2)


if __name__ == "__main__":
    unittest.main()
