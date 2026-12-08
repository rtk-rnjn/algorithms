#include <cassert>
#include <vector>

class Solution
{
public:
    void merge(std::vector<int> &first, int firstSize, const std::vector<int> &second, int secondSize)
    {
        int left = firstSize - 1;
        int right = secondSize - 1;
        int write = firstSize + secondSize - 1;
        while (right >= 0)
        {
            if (left >= 0 && first[left] > second[right]) first[write--] = first[left--];
            else first[write--] = second[right--];
        }
    }
};

int main()
{
    std::vector<int> first = {1, 2, 3, 0, 0, 0};
    Solution().merge(first, 3, {2, 5, 6}, 3);
    assert(first == std::vector<int>({1, 2, 2, 3, 5, 6}));
    return 0;
}
