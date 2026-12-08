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
