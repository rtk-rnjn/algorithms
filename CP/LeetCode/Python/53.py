# 53. Maximum Subarray


class Solution:
    def maxSubArray(self, nums: list[int]) -> int:
        current = maximum = nums[0]
        for num in nums[1:]:
            current = max(num, current + num)
            maximum = max(maximum, current)
        return maximum


if __name__ == "__main__":
    assert Solution().maxSubArray([-2, 1, -3, 4, -1, 2, 1, -5, 4]) == 6
