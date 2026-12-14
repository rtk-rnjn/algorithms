// 16. 3Sum Closest

import java.util.Arrays;

final class Solution {
    public int threeSumClosest(final int[] nums, final int target) {
        Arrays.sort(nums);
        int closest = nums[0] + nums[1] + nums[2];
        for (int i = 0; i < nums.length - 2; i++) {
            int left = i + 1;
            int right = nums.length - 1;
            while (left < right) {
                final int total = nums[i] + nums[left] + nums[right];
                if (Math.abs(target - total) < Math.abs(target - closest)) {
                    closest = total;
                }
                if (total < target) {
                    left++;
                } else {
                    right--;
                }
            }
        }
        return closest;
    }
}
