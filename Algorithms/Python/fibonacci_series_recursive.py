from __future__ import annotations


def fibonacci_series_recursive(count: int) -> list[int]:
    if count < 0:
        message = "count must not be negative"
        raise ValueError(message)

    def build(index: int, first: int, second: int) -> list[int]:
        if index == count:
            return []
        return [first, *build(index + 1, second, first + second)]

    return build(0, 0, 1)


if __name__ == "__main__":
    print(fibonacci_series_recursive(10))
