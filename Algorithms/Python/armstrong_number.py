from __future__ import annotations


def is_armstrong(number: int) -> bool:
    if number < 0:
        return False
    digits = [int(digit) for digit in str(number)]
    power = len(digits)
    return sum(digit**power for digit in digits) == number


if __name__ == "__main__":
    print(is_armstrong(153))
