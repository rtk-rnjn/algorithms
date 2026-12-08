from __future__ import annotations

from typing import Generic, TypeVar

T = TypeVar("T")


class Stack(Generic[T]):
    def __init__(self) -> None:
        self._items: list[T] = []

    def push(self, item: T) -> None:
        self._items.append(item)

    def pop(self) -> T:
        if not self._items:
            message = "stack is empty"
            raise IndexError(message)
        return self._items.pop()

    def peek(self) -> T:
        if not self._items:
            message = "stack is empty"
            raise IndexError(message)
        return self._items[-1]

    def is_empty(self) -> bool:
        return not self._items

    def __len__(self) -> int:
        return len(self._items)


if __name__ == "__main__":
    stack = Stack[int]()
    stack.push(1)
    stack.push(2)
    print(stack.pop())
