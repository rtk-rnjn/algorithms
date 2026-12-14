// 198. House Robber

final class Solution {
    public int rob(final int[] nums) {
        int previous = 0;
        int current = 0;
        for (final int num : nums) {
            final int next = Math.max(current, previous + num);
            previous = current;
            current = next;
        }
        return current;
    }
}
