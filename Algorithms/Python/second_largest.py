from __future__ import annotations


def second_largest(values: list[int]) -> int:
    largest: int | None = None
    second: int | None = None
    for value in values:
        if largest is None or value > largest:
            if value != largest:
                second = largest
            largest = value
        elif value != largest and (second is None or value > second):
            second = value
    if second is None:
        message = "at least two distinct values are required"
        raise ValueError(message)
    return second


if __name__ == "__main__":
    print(second_largest([4, 5, 6, 7, 45, 8, 9, 8]))
