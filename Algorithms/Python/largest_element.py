from __future__ import annotations


def largest_element(values: list[int]) -> int:
    if not values:
        message = "values must not be empty"
        raise ValueError(message)
    largest = values[0]
    for value in values[1:]:
        largest = max(largest, value)
    return largest


if __name__ == "__main__":
    print(largest_element([-1, -11, 5, 6, 7, 9]))
