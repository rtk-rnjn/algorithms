// 35. Search Insert Position

#include <assert.h>

int searchInsert(int *nums, int nums_size, int target)
{
    int low = 0;
    int high = nums_size;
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

int main(void)
{
    int nums[] = {1, 3, 5, 6};
    assert(searchInsert(nums, 4, 5) == 2);
    assert(searchInsert(nums, 4, 2) == 1);
    return 0;
}
