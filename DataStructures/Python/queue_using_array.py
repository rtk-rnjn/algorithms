from __future__ import annotations

from typing import Generic, TypeVar

T = TypeVar("T")


class Queue(Generic[T]):
    def __init__(self, capacity: int) -> None:
        if capacity <= 0:
            message = "capacity must be positive"
            raise ValueError(message)
        self._items: list[T | None] = [None] * capacity
        self._front = 0
        self._size = 0

    def enqueue(self, item: T) -> None:
        if self._size == len(self._items):
            message = "queue is full"
            raise OverflowError(message)
        self._items[(self._front + self._size) % len(self._items)] = item
        self._size += 1

    def dequeue(self) -> T:
        if self._size == 0:
            message = "queue is empty"
            raise IndexError(message)
        item = self._items[self._front]
        self._items[self._front] = None
        self._front = (self._front + 1) % len(self._items)
        self._size -= 1
        return item  # type: ignore[return-value]


if __name__ == "__main__":
    queue = Queue[int](3)
    queue.enqueue(8)
    print(queue.dequeue())
