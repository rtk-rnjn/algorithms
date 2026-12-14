// 67. Add Binary

final class Solution {
    public String addBinary(final String a, final String b) {
        int i = a.length() - 1;
        int j = b.length() - 1;
        int carry = 0;
        final StringBuilder result = new StringBuilder();
        while (i >= 0 || j >= 0 || carry != 0) {
            int total = carry;
            if (i >= 0) {
                total += a.charAt(i--) - '0';
            }
            if (j >= 0) {
                total += b.charAt(j--) - '0';
            }
            result.append(total % 2);
            carry = total / 2;
        }
        return result.reverse().toString();
    }
}
