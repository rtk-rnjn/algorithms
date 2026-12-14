from __future__ import annotations

from typing import TypeVar

T = TypeVar("T", bound=int | float)


def partition[T: int | float](arr: list[T], low: int, high: int) -> int:
    pivot = arr[high]
    i = low - 1
    for j in range(low, high):
        if arr[j] < pivot:
            i += 1
            arr[j], arr[i] = arr[i], arr[j]

    arr[i + 1], arr[high] = arr[high], arr[i + 1]
    return i + 1


def quicksort[T: int | float](arr: list[T]) -> list[T]:
    quicksort_helper(arr, 0, len(arr) - 1)
    return arr


def quicksort_helper[T: int | float](arr: list[T], low: int, high: int) -> None:
    if low < high:
        pivot = partition(arr, low, high)
        quicksort_helper(arr, low, pivot - 1)
        quicksort_helper(arr, pivot + 1, high)


if __name__ == "__main__":
    numbers = [1, 5, 2, 7, 3, 9, 4, 6, 8]
    print(quicksort(numbers))  # [1, 2, 3, 4, 5, 6, 7, 8, 9]
