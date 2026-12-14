# 198. House Robber


class Solution:
    def rob(self, nums: list[int]) -> int:
        previous, current = 0, 0
        for num in nums:
            previous, current = current, max(current, previous + num)
        return current
