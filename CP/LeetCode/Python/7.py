# 7. Reverse Integer


class Solution:
    def reverse(self, x: int) -> int:
        result = 0
        sign = -1 if x < 0 else 1
        x = abs(x)
        while x:
            digit = x % 10
            x //= 10
            if result > (2**31 - 1 - digit) // 10:
                return 0
            result = result * 10 + digit
        result *= sign
        return result if -(2**31) <= result <= 2**31 - 1 else 0


if __name__ == "__main__":
    assert Solution().reverse(123) == 321
    assert Solution().reverse(-123) == -321
