#include <cassert>
#include <algorithm>
#include <vector>

class Solution
{
public:
    int maxArea(const std::vector<int> &height)
    {
        int left = 0;
        int right = static_cast<int>(height.size()) - 1;
        int maximum = 0;
        while (left < right)
        {
            maximum = std::max(maximum, std::min(height[left], height[right]) * (right - left));
            if (height[left] < height[right]) ++left;
            else --right;
        }
        return maximum;
    }
};

int main()
{
    Solution solution;
    assert(solution.maxArea({1, 8, 6, 2, 5, 4, 8, 3, 7}) == 49);
    assert(solution.maxArea({1, 1}) == 1);
    return 0;
}
