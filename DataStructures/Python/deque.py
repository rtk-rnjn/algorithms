from __future__ import annotations

from typing import Generic, TypeVar

T = TypeVar("T")


class Deque(Generic[T]):
    def __init__(self, capacity: int) -> None:
        if capacity <= 0:
            message = "capacity must be positive"
            raise ValueError(message)
        self._items: list[T | None] = [None] * capacity
        self._front = 0
        self._size = 0

    def add_front(self, item: T) -> None:
        self._check_space()
        self._front = (self._front - 1) % len(self._items)
        self._items[self._front] = item
        self._size += 1

    def add_rear(self, item: T) -> None:
        self._check_space()
        rear = (self._front + self._size) % len(self._items)
        self._items[rear] = item
        self._size += 1

    def remove_front(self) -> T:
        self._check_item()
        item = self._items[self._front]
        self._items[self._front] = None
        self._front = (self._front + 1) % len(self._items)
        self._size -= 1
        return item  # type: ignore[return-value]

    def remove_rear(self) -> T:
        self._check_item()
        rear = (self._front + self._size - 1) % len(self._items)
        item = self._items[rear]
        self._items[rear] = None
        self._size -= 1
        return item  # type: ignore[return-value]

    def _check_space(self) -> None:
        if self._size == len(self._items):
            message = "deque is full"
            raise OverflowError(message)

    def _check_item(self) -> None:
        if self._size == 0:
            message = "deque is empty"
            raise IndexError(message)


if __name__ == "__main__":
    values = Deque[int](4)
    values.add_rear(2)
    values.add_front(1)
    print(values.remove_rear())
