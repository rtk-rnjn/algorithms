from __future__ import annotations

import math


def bellman_ford(
    vertices: int,
    edges: list[tuple[int, int, int]],
    source: int,
) -> tuple[list[int | float], bool]:
    if vertices < 0 or not 0 <= source < vertices:
        raise ValueError("invalid vertex count or source")
    for start, end, _ in edges:
        if not 0 <= start < vertices or not 0 <= end < vertices:
            raise ValueError("edge endpoint out of range")

    distances: list[int | float] = [math.inf] * vertices
    distances[source] = 0
    for _ in range(vertices - 1):
        changed = False
        for start, end, weight in edges:
            if distances[start] != math.inf and distances[start] + weight < distances[end]:
                distances[end] = distances[start] + weight
                changed = True
        if not changed:
            break
    has_no_negative_cycle = not any(distances[start] != math.inf and distances[start] + weight < distances[end] for start, end, weight in edges)
    return distances, has_no_negative_cycle


if __name__ == "__main__":
    edges = [(0, 1, 4), (0, 2, 5), (1, 2, -2), (2, 3, 3)]
    print(bellman_ford(4, edges, 0))
