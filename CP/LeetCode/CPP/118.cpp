// 118. Pascal's Triangle

#include <cassert>
#include <vector>

class Solution
{
public:
    std::vector<std::vector<int>> generate(int num_rows)
    {
        std::vector<std::vector<int>> result;
        for (int i = 0; i < num_rows; i++)
        {
            std::vector<int> row(i + 1, 1);
            for (int j = 1; j < i; j++)
            {
                row[j] = result[i - 1][j - 1] + result[i - 1][j];
            }
            result.push_back(row);
        }
        return result;
    }
};

int main()
{
    Solution solution;
    auto result = solution.generate(5);
    assert(result[4] == std::vector<int>({1, 4, 6, 4, 1}));
}
