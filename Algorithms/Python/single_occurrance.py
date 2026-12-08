from __future__ import annotations


def single_occurrance(values: list[int]) -> int:
    result = 0
    for value in values:
        result ^= value
    return result


if __name__ == "__main__":
    print(single_occurrance([1, 2, 3, 2, 1]))
