from __future__ import annotations

from typing import Generic, TypeVar

T = TypeVar("T")


class ArrayList(Generic[T]):
    def __init__(self) -> None:
        self._items: list[T] = []

    def append(self, item: T) -> None:
        self._items.append(item)

    def insert(self, index: int, item: T) -> None:
        if index < 0 or index > len(self._items):
            message = "index out of range"
            raise IndexError(message)
        self._items.insert(index, item)

    def remove(self, index: int) -> T:
        try:
            return self._items.pop(index)
        except IndexError as error:
            message = "index out of range"
            raise IndexError(message) from error

    def get(self, index: int) -> T:
        return self._items[index]

    def __len__(self) -> int:
        return len(self._items)

    def __repr__(self) -> str:
        return repr(self._items)


if __name__ == "__main__":
    values = ArrayList[int]()
    values.append(10)
    values.insert(0, 5)
    print(values)
