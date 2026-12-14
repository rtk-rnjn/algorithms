# 3151. Special Array I

from __future__ import annotations

import itertools


class Solution:
    def isArraySpecial(self, nums: list[int]) -> bool:
        return all((left & 1) != (right & 1) for left, right in itertools.pairwise(nums))


if __name__ == "__main__":
    print(Solution().isArraySpecial([1, 2, 3, 4]))
