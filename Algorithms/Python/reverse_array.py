from __future__ import annotations

from typing import TypeVar

T = TypeVar("T")


def reverse_array[T](values: list[T]) -> list[T]:
    left = 0
    right = len(values) - 1
    while left < right:
        values[left], values[right] = values[right], values[left]
        left += 1
        right -= 1
    return values


if __name__ == "__main__":
    print(reverse_array([1, 2, 3, 4, 5]))
