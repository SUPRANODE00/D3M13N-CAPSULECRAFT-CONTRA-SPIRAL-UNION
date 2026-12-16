"""WorldSpatialGrid — spatial partitioning & sector streaming (SIMULATED).

Python counterpart of the Three.js ``WorldGrid`` in ``pov.html`` and of the
Unity ``WorldGrid.cs`` pattern Erik supplied: an open world is partitioned
into fixed-size cells and only sectors within ``active_radius`` of the player
stay active, so geometry, vehicles, and NPCs far away cost nothing.

Defaults follow Erik's architecture spec: cell size 250 m, active radius 2
(a 5x5 sector window). The browser build uses 60 m cells for its smaller
simulated Houston grid; the algorithm is identical.

This module is a local simulation aid only: it tracks labelled entities in
memory, performs no network or external action, and every entity it holds is
SIMULATED. ``external_actions_enabled`` is False throughout the project.
"""
from __future__ import annotations

import math
from dataclasses import dataclass, field

Cell = tuple[int, int]


@dataclass
class GridEntity:
    """A labelled simulated entity registered in the grid."""

    entity_id: str
    kind: str  # e.g. "building", "vehicle", "npc", "server-node"
    x: float
    z: float
    state: str = "SIMULATED"
    active: bool = False


@dataclass
class StreamingUpdate:
    """Result of one ``update_streaming`` call."""

    center_cell: Cell
    loaded_cells: list[Cell]
    unloaded_cells: list[Cell]
    activated: list[str]
    deactivated: list[str]
    active_count: int
    state: str = "SIMULATED"
    external_actions_enabled: bool = False


@dataclass
class WorldSpatialGrid:
    """Fixed-cell spatial grid with radius-based sector streaming."""

    cell_size: float = 250.0
    active_radius: int = 2
    entities: dict[str, GridEntity] = field(default_factory=dict)
    loaded_cells: set[Cell] = field(default_factory=set)
    current_cell: Cell | None = None
    loads: int = 0
    unloads: int = 0

    def __post_init__(self) -> None:
        if self.cell_size <= 0:
            raise ValueError("cell_size must be positive")
        if self.active_radius < 0:
            raise ValueError("active_radius must be >= 0")

    # -- coordinates -----------------------------------------------------
    def world_to_cell(self, x: float, z: float) -> Cell:
        """Map world metres to a cell coordinate (floor division, negatives safe)."""
        return (math.floor(x / self.cell_size), math.floor(z / self.cell_size))

    def cell_center(self, cell: Cell) -> tuple[float, float]:
        return ((cell[0] + 0.5) * self.cell_size, (cell[1] + 0.5) * self.cell_size)

    def required_cells(self, center: Cell) -> set[Cell]:
        r = self.active_radius
        return {(center[0] + dx, center[1] + dz)
                for dx in range(-r, r + 1) for dz in range(-r, r + 1)}

    # -- entity registry ---------------------------------------------------
    def register(self, entity_id: str, kind: str, x: float, z: float) -> GridEntity:
        """Register (or move) a simulated entity; activation follows streaming."""
        entity = self.entities.get(entity_id)
        if entity is None:
            entity = GridEntity(entity_id=entity_id, kind=kind, x=x, z=z)
            self.entities[entity_id] = entity
        else:
            entity.kind, entity.x, entity.z = kind, x, z
        entity.active = self.world_to_cell(x, z) in self.loaded_cells
        return entity

    def unregister(self, entity_id: str) -> bool:
        return self.entities.pop(entity_id, None) is not None

    def entities_in_cell(self, cell: Cell) -> list[GridEntity]:
        return [e for e in self.entities.values()
                if self.world_to_cell(e.x, e.z) == cell]

    def active_entities(self, kind: str | None = None) -> list[GridEntity]:
        return [e for e in self.entities.values()
                if e.active and (kind is None or e.kind == kind)]

    # -- streaming ---------------------------------------------------------
    def update_streaming(self, player_x: float, player_z: float) -> StreamingUpdate:
        """Stream sectors around the player; load new cells, unload distant ones.

        Entities in loaded cells become active; entities whose cell unloads
        become inactive (kept registered, costing no simulation). Calling
        again inside the same cell is a no-op for sector loading.
        """
        center = self.world_to_cell(player_x, player_z)
        required = self.required_cells(center)
        loaded = sorted(required - self.loaded_cells)
        unloaded = sorted(self.loaded_cells - required)
        self.loaded_cells = required
        self.current_cell = center
        self.loads += len(loaded)
        self.unloads += len(unloaded)

        activated, deactivated = [], []
        for entity in self.entities.values():
            now_active = self.world_to_cell(entity.x, entity.z) in required
            if now_active and not entity.active:
                activated.append(entity.entity_id)
            elif entity.active and not now_active:
                deactivated.append(entity.entity_id)
            entity.active = now_active

        return StreamingUpdate(
            center_cell=center,
            loaded_cells=loaded,
            unloaded_cells=unloaded,
            activated=sorted(activated),
            deactivated=sorted(deactivated),
            active_count=sum(1 for e in self.entities.values() if e.active),
        )

    def status(self) -> dict:
        return {
            "cell_size_m": self.cell_size,
            "active_radius": self.active_radius,
            "current_cell": self.current_cell,
            "loaded_sectors": len(self.loaded_cells),
            "registered_entities": len(self.entities),
            "active_entities": len(self.active_entities()),
            "sector_loads": self.loads,
            "sector_unloads": self.unloads,
            "state": "SIMULATED",
            "external_actions_enabled": False,
        }
