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
