#include <cassert>
#include <algorithm>
#include <string>

class Solution
{
public:
    int maxDepth(const std::string &value)
    {
        int depth = 0;
        int maximum = 0;
        for (char character : value)
        {
            if (character == '(') maximum = std::max(maximum, ++depth);
            else if (character == ')') --depth;
        }
        return maximum;
    }
};

int main()
{
    Solution solution;
    assert(solution.maxDepth("(1+(2*3)+((8)/4))+1") == 3);
    assert(solution.maxDepth("1") == 0);
    return 0;
}
