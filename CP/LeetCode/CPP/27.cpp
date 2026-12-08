#include <cassert>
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

int main()
{
    std::vector<int> values = {3, 2, 2, 3};
    const int size = Solution().removeElement(values, 3);
    assert(size == 2);
    assert(std::vector<int>(values.begin(), values.begin() + size) == std::vector<int>({2, 2}));
    return 0;
}
