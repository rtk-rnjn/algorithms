// 66. Plus One

final class Solution {
    public int[] plusOne(final int[] digits) {
        for (int i = digits.length - 1; i >= 0; i--) {
            if (digits[i] < 9) {
                digits[i]++;
                return digits;
            }
            digits[i] = 0;
        }
        final int[] result = new int[digits.length + 1];
        result[0] = 1;
        return result;
    }
}
