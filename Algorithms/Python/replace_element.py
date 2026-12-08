from __future__ import annotations


def replace_element(values: list[int], target: int, replacement: int) -> int:
    count = 0
    for index, value in enumerate(values):
        if value == target:
            values[index] = replacement
            count += 1
    return count


if __name__ == "__main__":
    values = [1, 2, 3, 4, 3]
    print(replace_element(values, 3, 7), values)
