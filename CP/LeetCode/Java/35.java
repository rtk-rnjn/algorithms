// 35. Search Insert Position

final class Solution {
    public int searchInsert(final int[] nums, final int target) {
        int low = 0;
        int high = nums.length;
        while (low < high) {
            final int middle = low + (high - low) / 2;
            if (nums[middle] < target) {
                low = middle + 1;
            } else {
                high = middle;
            }
        }
        return low;
    }
}
