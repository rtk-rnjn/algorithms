from __future__ import annotations


def gcd(left: int, right: int) -> int:
    while right:
        left, right = right, left % right
    return abs(left)


if __name__ == "__main__":
    print(gcd(10, 15))
