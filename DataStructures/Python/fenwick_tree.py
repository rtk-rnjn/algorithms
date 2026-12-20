class FenwickTree:
    def __init__(self, values: list[int] | int) -> None:
        if isinstance(values, int):
            if values < 0:
                raise ValueError("size must be non-negative")
            values = [0] * values
        self._size = len(values)
        self._tree = [0] * (self._size + 1)
        for index, value in enumerate(values):
            self.add(index, value)

    def add(self, index: int, delta: int) -> None:
        self._check_index(index)
        index += 1
        while index <= self._size:
            self._tree[index] += delta
            index += index & -index

    def prefix_sum(self, end: int) -> int:
        if end < 0 or end >= self._size:
            raise IndexError("index out of range")
        total = 0
        index = end + 1
        while index:
            total += self._tree[index]
            index -= index & -index
        return total

    def range_sum(self, start: int, end: int) -> int:
        if start < 0 or end < start or end >= self._size:
            raise IndexError("invalid query range")
        return self.prefix_sum(end) - (self.prefix_sum(start - 1) if start else 0)

    def _check_index(self, index: int) -> None:
        if not 0 <= index < self._size:
            raise IndexError("index out of range")


if __name__ == "__main__":
    tree = FenwickTree([1, 2, 3, 4])
    print(tree.range_sum(1, 3))
