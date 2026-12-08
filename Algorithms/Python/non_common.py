from __future__ import annotations


def non_common_elements(first: list[int], second: list[int]) -> list[int]:
    left = sorted(first)
    right = sorted(second)
    result = []
    i = 0
    j = 0
    while i < len(left) and j < len(right):
        if left[i] < right[j]:
            result.append(left[i])
            i += 1
        elif left[i] > right[j]:
            result.append(right[j])
            j += 1
        else:
            i += 1
            j += 1
    result.extend(left[i:])
    result.extend(right[j:])
    return result


if __name__ == "__main__":
    print(non_common_elements([1, 2, 3, 4], [2, 4, 6]))
