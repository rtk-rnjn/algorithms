from __future__ import annotations

from typing import TypeVar

T = TypeVar("T")


class BinaryHeap[T]:
    def __init__(self, *, minimum: bool = True) -> None:
        self._items: list[T] = []
        self._minimum = minimum

    def _before(self, first: T, second: T) -> bool:
        return first < second if self._minimum else first > second

    def push(self, value: T) -> None:
        self._items.append(value)
        child = len(self._items) - 1
        while child:
            parent = (child - 1) // 2
            if not self._before(self._items[child], self._items[parent]):
                break
            self._items[child], self._items[parent] = self._items[parent], self._items[child]
            child = parent

    def peek(self) -> T:
        if not self._items:
            raise IndexError("heap is empty")
        return self._items[0]

    def pop(self) -> T:
        if not self._items:
            raise IndexError("heap is empty")
        root = self._items[0]
        last = self._items.pop()
        if self._items:
            self._items[0] = last
            parent = 0
            while 2 * parent + 1 < len(self._items):
                child = 2 * parent + 1
                right = child + 1
                if right < len(self._items) and self._before(self._items[right], self._items[child]):
                    child = right
                if not self._before(self._items[child], self._items[parent]):
                    break
                self._items[parent], self._items[child] = self._items[child], self._items[parent]
                parent = child
        return root

    def __len__(self) -> int:
        return len(self._items)


if __name__ == "__main__":
    heap = BinaryHeap[int]()
    for item in (5, 2, 8, 1):
        heap.push(item)
    print([heap.pop() for _ in range(len(heap))])
