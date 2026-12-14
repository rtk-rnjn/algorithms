# 118. Pascal's Triangle


class Solution:
    def generate(self, num_rows: int) -> list[list[int]]:
        result: list[list[int]] = []
        for i in range(num_rows):
            row = [1] * (i + 1)
            for j in range(1, i):
                row[j] = result[i - 1][j - 1] + result[i - 1][j]
            result.append(row)
        return result


if __name__ == "__main__":
    assert Solution().generate(5)[4] == [1, 4, 6, 4, 1]
