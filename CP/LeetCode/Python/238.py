# 238. Product of Array Except Self


class Solution:
    def productExceptSelf(self, nums: list[int]) -> list[int]:
        result = [1] * len(nums)
        left = 1
        for i, num in enumerate(nums):
            result[i] = left
            left *= num
        right = 1
        for i in range(len(nums) - 1, -1, -1):
            result[i] *= right
            right *= nums[i]
        return result
