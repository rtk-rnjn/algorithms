from __future__ import annotations


def move_by_d_position(values: list[int], distance: int) -> list[int]:
    if not values:
        return values
    shift = distance % len(values)
    values[:] = values[shift:] + values[:shift]
    return values


if __name__ == "__main__":
    print(move_by_d_position([1, 2, 3, 4, 5], 2))
