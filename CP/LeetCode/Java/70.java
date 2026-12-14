// 70. Climbing Stairs

final class Solution {
    public int climbStairs(final int n) {
        int first = 1;
        int second = 1;
        for (int i = 1; i < n; i++) {
            final int next = first + second;
            first = second;
            second = next;
        }
        return second;
    }
}
