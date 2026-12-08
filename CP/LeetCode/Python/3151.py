# 3151. Special Array I

from __future__ import annotations


class Solution:
    def isArraySpecial(self, nums: list[int]) -> bool:
        return all((left & 1) != (right & 1) for left, right in zip(nums, nums[1:], strict=True))


if __name__ == "__main__":
    print(Solution().isArraySpecial([1, 2, 3, 4]))
