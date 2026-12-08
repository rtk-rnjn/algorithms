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
