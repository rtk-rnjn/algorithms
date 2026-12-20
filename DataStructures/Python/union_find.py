class UnionFind:
    def __init__(self, size: int) -> None:
        if size < 0:
            raise ValueError("size must be non-negative")
        self._parent = list(range(size))
        self._rank = [0] * size
        self._components = size

    def find(self, item: int) -> int:
        self._check(item)
        if self._parent[item] != item:
            self._parent[item] = self.find(self._parent[item])
        return self._parent[item]

    def union(self, first: int, second: int) -> bool:
        root_a, root_b = self.find(first), self.find(second)
        if root_a == root_b:
            return False
        if self._rank[root_a] < self._rank[root_b]:
            root_a, root_b = root_b, root_a
        self._parent[root_b] = root_a
        if self._rank[root_a] == self._rank[root_b]:
            self._rank[root_a] += 1
        self._components -= 1
        return True

    def connected(self, first: int, second: int) -> bool:
        return self.find(first) == self.find(second)

    @property
    def components(self) -> int:
        return self._components

    def _check(self, item: int) -> None:
        if not 0 <= item < len(self._parent):
            raise IndexError("item out of range")


if __name__ == "__main__":
    groups = UnionFind(5)
    groups.union(0, 1)
    print(groups.connected(0, 1), groups.components)
