#include <cassert>
#include <algorithm>
#include <vector>

class Solution
{
public:
    void rotate(std::vector<std::vector<int>> &matrix)
    {
        const size_t size = matrix.size();
        for (size_t row = 0; row < size; ++row)
            for (size_t column = row + 1; column < size; ++column)
                std::swap(matrix[row][column], matrix[column][row]);
        for (auto &row : matrix) std::reverse(row.begin(), row.end());
    }
};

int main()
{
    std::vector<std::vector<int>> matrix = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    Solution().rotate(matrix);
    assert(matrix == std::vector<std::vector<int>>({{7, 4, 1}, {8, 5, 2}, {9, 6, 3}}));
    return 0;
}
