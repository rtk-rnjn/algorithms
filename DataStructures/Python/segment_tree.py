class SegmentTree:
    def __init__(self, values: list[int]) -> None:
        self._size = len(values)
        self._tree = [0] * (4 * self._size) if self._size else []
        if self._size:
            self._build(values, 1, 0, self._size - 1)

    def _build(self, values: list[int], node: int, left: int, right: int) -> None:
        if left == right:
            self._tree[node] = values[left]
            return
        middle = (left + right) // 2
        self._build(values, node * 2, left, middle)
        self._build(values, node * 2 + 1, middle + 1, right)
        self._tree[node] = self._tree[node * 2] + self._tree[node * 2 + 1]

    def update(self, index: int, value: int) -> None:
        self._check_index(index)
        self._update(1, 0, self._size - 1, index, value)

    def _update(self, node: int, left: int, right: int, index: int, value: int) -> None:
        if left == right:
            self._tree[node] = value
            return
        middle = (left + right) // 2
        if index <= middle:
            self._update(node * 2, left, middle, index, value)
        else:
            self._update(node * 2 + 1, middle + 1, right, index, value)
        self._tree[node] = self._tree[node * 2] + self._tree[node * 2 + 1]

    def query(self, start: int, end: int) -> int:
        self._check_range(start, end)
        return self._query(1, 0, self._size - 1, start, end)

    def _query(self, node: int, left: int, right: int, start: int, end: int) -> int:
        if start <= left and right <= end:
            return self._tree[node]
        middle = (left + right) // 2
        result = 0
        if start <= middle:
            result += self._query(node * 2, left, middle, start, end)
        if end > middle:
            result += self._query(node * 2 + 1, middle + 1, right, start, end)
        return result

    def _check_index(self, index: int) -> None:
        if not 0 <= index < self._size:
            raise IndexError("index out of range")

    def _check_range(self, start: int, end: int) -> None:
        if start < 0 or end < start or end >= self._size:
            raise IndexError("invalid query range")


if __name__ == "__main__":
    tree = SegmentTree([1, 2, 3, 4])
    print(tree.query(1, 3))
