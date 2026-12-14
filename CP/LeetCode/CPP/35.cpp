// 35. Search Insert Position

#include <cassert>
#include <vector>

class Solution
{
public:
    int searchInsert(std::vector<int> &nums, int target)
    {
        int low = 0;
        int high = static_cast<int>(nums.size());
        while (low < high)
        {
            int middle = low + (high - low) / 2;
            if (nums[middle] < target)
            {
                low = middle + 1;
            }
            else
            {
                high = middle;
            }
        }
        return low;
    }
};

int main()
{
    Solution solution;
    std::vector<int> nums = {1, 3, 5, 6};
    assert(solution.searchInsert(nums, 5) == 2);
    assert(solution.searchInsert(nums, 2) == 1);
}
