from __future__ import annotations


def pair_product(values: list[int], product: int) -> list[tuple[int, int]]:
    pairs = []
    for left in range(len(values)):
        for right in range(left + 1, len(values)):
            if values[left] * values[right] == product:
                pairs.append((values[left], values[right]))
    return pairs


if __name__ == "__main__":
    print(pair_product([1, 2, 3, 4, 5, 6], 6))
