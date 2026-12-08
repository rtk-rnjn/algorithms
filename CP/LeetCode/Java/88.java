final class Solution {
    public void merge(final int[] first, final int firstSize, final int[] second, final int secondSize) {
        int left = firstSize - 1;
        int right = secondSize - 1;
        int write = firstSize + secondSize - 1;
        while (right >= 0) {
            if (left >= 0 && first[left] > second[right]) {
                first[write--] = first[left--];
            } else {
                first[write--] = second[right--];
            }
        }
    }
}
