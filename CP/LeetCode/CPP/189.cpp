#include <cassert>
#include <algorithm>
#include <vector>

class Solution
{
public:
    void rotate(std::vector<int> &values, int amount)
    {
        if (values.empty()) return;
        const int shift = amount % static_cast<int>(values.size());
        std::reverse(values.begin(), values.end());
        std::reverse(values.begin(), values.begin() + shift);
        std::reverse(values.begin() + shift, values.end());
    }
};

int main()
{
    std::vector<int> values = {1, 2, 3, 4, 5, 6, 7};
    Solution().rotate(values, 3);
    assert(values == std::vector<int>({5, 6, 7, 1, 2, 3, 4}));
    values = {1, 2, 3};
    Solution().rotate(values, 0);
    assert(values == std::vector<int>({1, 2, 3}));
    return 0;
}
