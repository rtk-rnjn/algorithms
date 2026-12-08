#include <cassert>
#include <vector>

class Solution
{
public:
    int uniquePaths(int rows, int columns)
    {
        std::vector<int> paths(columns, 1);
        for (int row = 1; row < rows; ++row)
            for (int column = 1; column < columns; ++column) paths[column] += paths[column - 1];
        return paths.back();
    }
};

int main()
{
    Solution solution;
    assert(solution.uniquePaths(3, 7) == 28);
    assert(solution.uniquePaths(3, 2) == 3);
    return 0;
}
