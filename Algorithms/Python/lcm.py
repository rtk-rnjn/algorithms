from __future__ import annotations

from math import gcd


def lcm(left: int, right: int) -> int:
    if left == 0 or right == 0:
        return 0
    return abs(left // gcd(left, right) * right)


if __name__ == "__main__":
    print(lcm(12, 18))
