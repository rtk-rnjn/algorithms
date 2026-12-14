// 53. Maximum Subarray

#include <algorithm>
#include <cassert>
#include <vector>

class Solution
{
public:
    int maxSubArray(std::vector<int> &nums)
    {
        int current = nums[0];
        int maximum = nums[0];
        for (int i = 1; i < static_cast<int>(nums.size()); i++)
        {
            current = std::max(nums[i], current + nums[i]);
            maximum = std::max(maximum, current);
        }
        return maximum;
    }
};

int main()
{
    Solution solution;
    std::vector<int> nums = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    assert(solution.maxSubArray(nums) == 6);
}
