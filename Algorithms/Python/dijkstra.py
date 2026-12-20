from __future__ import annotations

import heapq
import math


def dijkstra(
    vertices: int,
    edges: list[tuple[int, int, int]],
    source: int,
) -> list[int | float]:
    if vertices < 0 or not 0 <= source < vertices:
        raise ValueError("invalid vertex count or source")
    adjacency: list[list[tuple[int, int]]] = [[] for _ in range(vertices)]
    for start, end, weight in edges:
        if not 0 <= start < vertices or not 0 <= end < vertices:
            raise ValueError("edge endpoint out of range")
        if weight < 0:
            raise ValueError("Dijkstra requires non-negative edge weights")
        adjacency[start].append((end, weight))

    distances: list[int | float] = [math.inf] * vertices
    distances[source] = 0
    queue = [(0, source)]
    while queue:
        distance, vertex = heapq.heappop(queue)
        if distance != distances[vertex]:
            continue
        for neighbor, weight in adjacency[vertex]:
            candidate = distance + weight
            if candidate < distances[neighbor]:
                distances[neighbor] = candidate
                heapq.heappush(queue, (candidate, neighbor))
    return distances


if __name__ == "__main__":
    print(dijkstra(5, [(0, 1, 4), (0, 2, 1), (2, 1, 2), (1, 3, 1)], 0))
