
final class Solution {
    public int maxArea(final int[] height) {
        int left = 0;
        int right = height.length - 1;
        int maximum = 0;
        while (left < right) {
            maximum = Math.max(maximum, Math.min(height[left], height[right]) * (right - left));
            if (height[left] < height[right]) {
                left++;
            } else {
                right--;
            }
        }
        return maximum;
    }
}
