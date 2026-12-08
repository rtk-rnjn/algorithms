#include <algorithm>
#include <vector>

class Solution
{
public:
    int minimumTotal(const std::vector<std::vector<int>> &triangle)
    {
        std::vector<int> totals = triangle.back();
        for (int row = static_cast<int>(triangle.size()) - 2; row >= 0; --row)
            for (size_t column = 0; column < triangle[row].size(); ++column)
                totals[column] = triangle[row][column] + std::min(totals[column], totals[column + 1]);
        return totals[0];
    }
};
