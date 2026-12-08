from __future__ import annotations

from typing import Generic, TypeVar

T = TypeVar("T")


class Vector(Generic[T]):
    def __init__(self, capacity: int = 4) -> None:
        if capacity <= 0:
            message = "capacity must be positive"
            raise ValueError(message)
        self._capacity = capacity
        self._size = 0
        self._items: list[T | None] = [None] * capacity

    def append(self, value: T) -> None:
        if self._size == self._capacity:
            self._resize(self._capacity * 2)
        self._items[self._size] = value
        self._size += 1

    def get(self, index: int) -> T:
        if index < 0 or index >= self._size:
            message = "index out of range"
            raise IndexError(message)
        return self._items[index]  # type: ignore[return-value]

    def _resize(self, capacity: int) -> None:
        self._items.extend([None] * (capacity - self._capacity))
        self._capacity = capacity

    def __len__(self) -> int:
        return self._size


if __name__ == "__main__":
    vector = Vector[int]()
    for value in range(6):
        vector.append(value)
    print([vector.get(index) for index in range(len(vector))])
