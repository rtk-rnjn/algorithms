from __future__ import annotations


def print_head_recursive(values: list[int], index: int = 0) -> None:
    if index == len(values):
        return
    print(values[index])
    print_head_recursive(values, index + 1)


if __name__ == "__main__":
    print_head_recursive([4, 5, 6, 7, 8, 9])
