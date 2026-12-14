# 67. Add Binary


class Solution:
    def addBinary(self, a: str, b: str) -> str:
        i, j, carry = len(a) - 1, len(b) - 1, 0
        result = []
        while i >= 0 or j >= 0 or carry:
            total = carry
            if i >= 0:
                total += ord(a[i]) - ord("0")
                i -= 1
            if j >= 0:
                total += ord(b[j]) - ord("0")
                j -= 1
            result.append(str(total & 1))
            carry = total >> 1
        return "".join(reversed(result))


if __name__ == "__main__":
    assert Solution().addBinary("11", "1") == "100"
