#include <cassert>
#include <vector>

class Solution
{
public:
    int findMin(const std::vector<int> &values)
    {
        int left = 0;
        int right = static_cast<int>(values.size()) - 1;
        while (left < right)
        {
            const int middle = left + (right - left) / 2;
            if (values[middle] > values[right]) left = middle + 1;
            else right = middle;
        }
        return values[left];
    }
};

int main()
{
    Solution solution;
    assert(solution.findMin({3, 4, 5, 1, 2}) == 1);
    assert(solution.findMin({11}) == 11);
    return 0;
}
