// 7. Reverse Integer

final class Solution {
    public int reverse(final int value) {
        int result = 0;
        int remaining = value;
        while (remaining != 0) {
            final int digit = remaining % 10;
            remaining /= 10;
            if (result > Integer.MAX_VALUE / 10
                    || (result == Integer.MAX_VALUE / 10 && digit > 7)) {
                return 0;
            }
            if (result < Integer.MIN_VALUE / 10
                    || (result == Integer.MIN_VALUE / 10 && digit < -8)) {
                return 0;
            }
            result = result * 10 + digit;
        }
        return result;
    }

    public static void main(final String[] args) {
        final Solution solution = new Solution();
        System.out.println(solution.reverse(123));
        System.out.println(solution.reverse(-123));
    }
}
