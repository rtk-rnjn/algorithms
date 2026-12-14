from __future__ import annotations

from typing import TypeVar

T = TypeVar("T", bound=int | float)


def odd_even_sort[T: int | float](values: list[T]) -> list[T]:
    sorted_values = False
    while not sorted_values:
        sorted_values = True
        for index in range(1, len(values) - 1, 2):
            if values[index] > values[index + 1]:
                values[index], values[index + 1] = values[index + 1], values[index]
                sorted_values = False
        for index in range(0, len(values) - 1, 2):
            if values[index] > values[index + 1]:
                values[index], values[index + 1] = values[index + 1], values[index]
                sorted_values = False
    return values


if __name__ == "__main__":
    print(odd_even_sort([5, 3, 2, 4, 1]))
