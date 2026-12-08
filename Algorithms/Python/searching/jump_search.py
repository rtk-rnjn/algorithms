from __future__ import annotations

from math import isqrt


def jump_search(arr: list[int], target: int) -> int:
    if not arr:
        return -1
    step = isqrt(len(arr)) or 1
    start = 0
    end = step
    while start < len(arr) and arr[min(end, len(arr)) - 1] < target:
        start = end
        end += step
    for index in range(start, min(end, len(arr))):
        if arr[index] == target:
            return index
    return -1


if __name__ == "__main__":
    print(jump_search([1, 3, 5, 7, 9, 11], 7))
