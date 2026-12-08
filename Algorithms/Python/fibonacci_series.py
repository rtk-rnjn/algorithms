from __future__ import annotations


def fibonacci_series(count: int) -> list[int]:
    if count < 0:
        message = "count must not be negative"
        raise ValueError(message)
    result = []
    first, second = 0, 1
    for _ in range(count):
        result.append(first)
        first, second = second, first + second
    return result


if __name__ == "__main__":
    print(fibonacci_series(10))
