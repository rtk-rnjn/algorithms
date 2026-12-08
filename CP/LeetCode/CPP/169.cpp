#include <cassert>
#include <vector>

class Solution
{
public:
    int majorityElement(const std::vector<int> &values)
    {
        int candidate = 0;
        int votes = 0;
        for (int value : values)
        {
            if (votes == 0) candidate = value;
            votes += value == candidate ? 1 : -1;
        }
        return candidate;
    }
};

int main()
{
    Solution solution;
    assert(solution.majorityElement({3, 2, 3}) == 3);
    assert(solution.majorityElement({2, 2, 1, 1, 1, 2, 2}) == 2);
    return 0;
}
