final class Solution {
    public void rotate(final int[] values, final int amount) {
        if (values.length == 0) {
            return;
        }
        final int shift = amount % values.length;
        reverse(values, 0, values.length - 1);
        reverse(values, 0, shift - 1);
        reverse(values, shift, values.length - 1);
    }

    private void reverse(final int[] values, final int start, final int end) {
        int left = start;
        int right = end;
        while (left < right) {
            final int temporary = values[left];
            values[left++] = values[right];
            values[right--] = temporary;
        }
    }
}
