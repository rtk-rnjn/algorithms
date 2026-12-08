from __future__ import annotations

from typing import Generic, TypeVar

T = TypeVar("T")


class Queue(Generic[T]):
    def __init__(self) -> None:
        self._items: list[T] = []
        self._front = 0

    def enqueue(self, item: T) -> None:
        self._items.append(item)

    def dequeue(self) -> T:
        if self.is_empty():
            message = "queue is empty"
            raise IndexError(message)
        item = self._items[self._front]
        self._front += 1
        if self._front > 32 and self._front * 2 >= len(self._items):
            self._items = self._items[self._front :]
            self._front = 0
        return item

    def is_empty(self) -> bool:
        return self._front == len(self._items)

    def __len__(self) -> int:
        return len(self._items) - self._front


if __name__ == "__main__":
    queue = Queue[int]()
    queue.enqueue(1)
    queue.enqueue(2)
    print(queue.dequeue())
