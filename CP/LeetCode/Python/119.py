# 119. Pascal's Triangle II


class Solution:
    def getRow(self, row_index: int) -> list[int]:
        row = [1]
        for i in range(1, row_index + 1):
            for j in range(i - 1, 0, -1):
                row[j] += row[j - 1]
            row.append(1)
        return row


if __name__ == "__main__":
    assert Solution().getRow(3) == [1, 3, 3, 1]
