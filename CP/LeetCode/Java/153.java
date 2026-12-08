final class Solution {
    public int findMin(final int[] values) {
        int left = 0;
        int right = values.length - 1;
        while (left < right) {
            final int middle = left + (right - left) / 2;
            if (values[middle] > values[right]) {
                left = middle + 1;
            } else {
                right = middle;
            }
        }
        return values[left];
    }
}
