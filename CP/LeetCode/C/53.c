// 53. Maximum Subarray

#include <assert.h>

int maxSubArray(int *nums, int nums_size)
{
    int current = nums[0];
    int maximum = nums[0];
    for (int i = 1; i < nums_size; i++)
    {
        current = nums[i] > current + nums[i] ? nums[i] : current + nums[i];
        maximum = maximum > current ? maximum : current;
    }
    return maximum;
}

int main(void)
{
    int nums[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    assert(maxSubArray(nums, 9) == 6);
    return 0;
}
