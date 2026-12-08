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
