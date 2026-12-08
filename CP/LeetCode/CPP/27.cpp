#include <vector>

class Solution
{
public:
    int removeElement(std::vector<int> &values, int target)
    {
        int write = 0;
        for (int value : values) if (value != target) values[write++] = value;
        return write;
    }
};
