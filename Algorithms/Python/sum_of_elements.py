from __future__ import annotations


def sum_of_elements(values: list[int]) -> int:
    total = 0
    for value in values:
        total += value
    return total


if __name__ == "__main__":
    print(sum_of_elements([2, 13, 14, 3, 5]))
