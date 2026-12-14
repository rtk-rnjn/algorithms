// 238. Product of Array Except Self

final class Solution {
    public int[] productExceptSelf(final int[] nums) {
        final int[] result = new int[nums.length];
        int left = 1;
        for (int i = 0; i < nums.length; i++) {
            result[i] = left;
            left *= nums[i];
        }
        int right = 1;
        for (int i = nums.length - 1; i >= 0; i--) {
            result[i] *= right;
            right *= nums[i];
        }
        return result;
    }
}
