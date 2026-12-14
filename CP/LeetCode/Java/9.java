// 9. Palindrome Number

final class Solution {
    public boolean isPalindrome(final int value) {
        if (value < 0 || (value % 10 == 0 && value != 0)) {
            return false;
        }
        int remaining = value;
        int reversed = 0;
        while (remaining > reversed) {
            reversed = reversed * 10 + remaining % 10;
            remaining /= 10;
        }
        return remaining == reversed || remaining == reversed / 10;
    }
}
