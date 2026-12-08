from __future__ import annotations

from typing import Generic, TypeVar

T = TypeVar("T")


class Stack(Generic[T]):
    def __init__(self, capacity: int) -> None:
        if capacity <= 0:
            message = "capacity must be positive"
            raise ValueError(message)
        self._items: list[T | None] = [None] * capacity
        self._size = 0

    def push(self, item: T) -> None:
        if self._size == len(self._items):
            message = "stack is full"
            raise OverflowError(message)
        self._items[self._size] = item
        self._size += 1

    def pop(self) -> T:
        if self._size == 0:
            message = "stack is empty"
            raise IndexError(message)
        self._size -= 1
        item = self._items[self._size]
        self._items[self._size] = None
        return item  # type: ignore[return-value]

    def peek(self) -> T:
        if self._size == 0:
            message = "stack is empty"
            raise IndexError(message)
        return self._items[self._size - 1]  # type: ignore[return-value]


if __name__ == "__main__":
    stack = Stack[int](3)
    stack.push(4)
    print(stack.peek())
