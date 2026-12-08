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
