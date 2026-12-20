from __future__ import annotations


class _DisjointSet:
    def __init__(self, size: int) -> None:
        self.parent = list(range(size))
        self.rank = [0] * size

    def find(self, item: int) -> int:
        if self.parent[item] != item:
            self.parent[item] = self.find(self.parent[item])
        return self.parent[item]

    def union(self, first: int, second: int) -> bool:
        root_a, root_b = self.find(first), self.find(second)
        if root_a == root_b:
            return False
        if self.rank[root_a] < self.rank[root_b]:
            root_a, root_b = root_b, root_a
        self.parent[root_b] = root_a
        if self.rank[root_a] == self.rank[root_b]:
            self.rank[root_a] += 1
        return True


def kruskal(
    vertices: int,
    edges: list[tuple[int, int, int]],
) -> tuple[int, list[tuple[int, int, int]]]:
    if vertices < 0:
        raise ValueError("vertices must be non-negative")
    if any(not 0 <= start < vertices or not 0 <= end < vertices for start, end, _ in edges):
        raise ValueError("edge endpoint out of range")

    sets = _DisjointSet(vertices)
    selected: list[tuple[int, int, int]] = []
    total_weight = 0
    for start, end, weight in sorted(edges, key=lambda edge: edge[2]):
        if sets.union(start, end):
            selected.append((start, end, weight))
            total_weight += weight
            if len(selected) == vertices - 1:
                break
    return total_weight, selected


if __name__ == "__main__":
    edges = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 3)]
    print(kruskal(4, edges))
