from __future__ import annotations

from typing import Generic, TypeVar

T = TypeVar("T")


class CircularQueue(Generic[T]):
    def __init__(self, capacity: int) -> None:
        if capacity <= 0:
            message = "capacity must be positive"
            raise ValueError(message)
        self._items: list[T | None] = [None] * capacity
        self._front = 0
        self._count = 0

    def enqueue(self, item: T) -> None:
        if self._count == len(self._items):
            message = "queue is full"
            raise OverflowError(message)
        index = (self._front + self._count) % len(self._items)
        self._items[index] = item
        self._count += 1

    def dequeue(self) -> T:
        if self._count == 0:
            message = "queue is empty"
            raise IndexError(message)
        item = self._items[self._front]
        self._items[self._front] = None
        self._front = (self._front + 1) % len(self._items)
        self._count -= 1
        return item  # type: ignore[return-value]

    def __len__(self) -> int:
        return self._count


if __name__ == "__main__":
    queue = CircularQueue[int](3)
    queue.enqueue(1)
    queue.enqueue(2)
    print(queue.dequeue())
