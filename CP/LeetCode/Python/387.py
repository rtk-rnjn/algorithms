# 387. First Unique Character in a String

from __future__ import annotations

from collections import Counter


class Solution:
    def firstUniqChar(self, s: str) -> int:
        counts = Counter(s)
        return next((index for index, char in enumerate(s) if counts[char] == 1), -1)


if __name__ == "__main__":
    print(Solution().firstUniqChar("leetcode"))
