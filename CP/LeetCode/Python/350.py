# 350. Intersection of Two Arrays II

from __future__ import annotations

from collections import Counter


class Solution:
    def intersect(self, nums1: list[int], nums2: list[int]) -> list[int]:
        remaining = Counter(nums1)
        result = []
        for value in nums2:
            if remaining[value] > 0:
                result.append(value)
                remaining[value] -= 1
        return result


if __name__ == "__main__":
    print(Solution().intersect([1, 2, 2, 1], [2, 2]))
