from __future__ import annotations


def factorial_tail_recursive(number: int, accumulator: int = 1) -> int:
    if number < 0:
        message = "number must not be negative"
        raise ValueError(message)
    if number <= 1:
        return accumulator
    return factorial_tail_recursive(number - 1, accumulator * number)


if __name__ == "__main__":
    print(factorial_tail_recursive(5))
