import sys, unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "src"))
from contra_spiral.spatial_grid import WorldSpatialGrid


class TestWorldSpatialGrid(unittest.TestCase):
    def test_defaults_cell_250_radius_2(self):
        g = WorldSpatialGrid()
        self.assertEqual(g.cell_size, 250.0)
        self.assertEqual(g.active_radius, 2)

    def test_world_to_cell_floor_and_negatives(self):
        g = WorldSpatialGrid()
        self.assertEqual(g.world_to_cell(0, 0), (0, 0))
        self.assertEqual(g.world_to_cell(249.9, 250.0), (0, 1))
        self.assertEqual(g.world_to_cell(-1, -251), (-1, -2))

    def test_streaming_loads_5x5_window(self):
        g = WorldSpatialGrid()
        u = g.update_streaming(10, 10)
        self.assertEqual(u.center_cell, (0, 0))
        self.assertEqual(len(u.loaded_cells), 25)
        self.assertEqual(u.unloaded_cells, [])
        self.assertFalse(u.external_actions_enabled)
        self.assertEqual(u.state, "SIMULATED")

    def test_same_cell_is_noop(self):
        g = WorldSpatialGrid()
        g.update_streaming(10, 10)
        u = g.update_streaming(200, 240)
        self.assertEqual(u.loaded_cells, [])
        self.assertEqual(u.unloaded_cells, [])

    def test_moving_one_cell_streams_edge(self):
        g = WorldSpatialGrid()
        g.update_streaming(10, 10)
        u = g.update_streaming(260, 10)  # cell (1, 0)
        self.assertEqual(u.center_cell, (1, 0))
        self.assertEqual(len(u.loaded_cells), 5)    # new eastern column
        self.assertEqual(len(u.unloaded_cells), 5)  # western column dropped
        self.assertEqual(len(g.loaded_cells), 25)

    def test_register_activation_follows_streaming(self):
        g = WorldSpatialGrid()
        g.register("cruiser", "vehicle", 100, 100)
        g.register("far-node", "server-node", 5000, 5000)
        u = g.update_streaming(0, 0)
        self.assertIn("cruiser", u.activated)
        self.assertNotIn("far-node", u.activated)
        self.assertEqual([e.entity_id for e in g.active_entities()], ["cruiser"])
        u = g.update_streaming(5000, 5000)
        self.assertIn("cruiser", u.deactivated)
        self.assertIn("far-node", u.activated)

    def test_register_after_streaming_activates_immediately(self):
        g = WorldSpatialGrid()
        g.update_streaming(0, 0)
        e = g.register("npc-1", "npc", 50, -50)
        self.assertTrue(e.active)
        self.assertEqual(e.state, "SIMULATED")

    def test_unregister_and_status(self):
        g = WorldSpatialGrid(cell_size=60, active_radius=2)  # browser parity
        g.register("a", "building", 0, 0)
        g.update_streaming(0, 18)
        st = g.status()
        self.assertEqual(st["loaded_sectors"], 25)
        self.assertEqual(st["active_entities"], 1)
        self.assertFalse(st["external_actions_enabled"])
        self.assertTrue(g.unregister("a"))
        self.assertFalse(g.unregister("a"))

    def test_invalid_config_rejected(self):
        with self.assertRaises(ValueError):
            WorldSpatialGrid(cell_size=0)
        with self.assertRaises(ValueError):
            WorldSpatialGrid(active_radius=-1)


if __name__ == "__main__":
    unittest.main()
