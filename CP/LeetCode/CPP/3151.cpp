#include <cassert>
#include <vector>

class Solution
{
public:
    bool isArraySpecial(const std::vector<int> &values)
    {
        for (size_t i = 1; i < values.size(); ++i)
            if ((values[i] & 1) == (values[i - 1] & 1)) return false;
        return true;
    }
};

int main()
{
    Solution solution;
    assert(solution.isArraySpecial({1, 2, 3, 4}));
    assert(!solution.isArraySpecial({4, 3, 1, 6}));
    assert(solution.isArraySpecial({}));
    return 0;
}
