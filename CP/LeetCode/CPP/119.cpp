// 119. Pascal's Triangle II

#include <cassert>
#include <vector>

class Solution
{
public:
    std::vector<int> getRow(int row_index)
    {
        std::vector<int> row(1, 1);
        for (int i = 1; i <= row_index; i++)
        {
            for (int j = i - 1; j > 0; j--)
            {
                row[j] += row[j - 1];
            }
            row.push_back(1);
        }
        return row;
    }
};

int main()
{
    Solution solution;
    assert(solution.getRow(3) == std::vector<int>({1, 3, 3, 1}));
}
