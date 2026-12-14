// 66. Plus One

#include <cassert>
#include <vector>

class Solution
{
public:
    std::vector<int> plusOne(std::vector<int> &digits)
    {
        for (int i = static_cast<int>(digits.size()) - 1; i >= 0; i--)
        {
            if (digits[i] < 9)
            {
                digits[i]++;
                return digits;
            }
            digits[i] = 0;
        }
        digits.insert(digits.begin(), 1);
        return digits;
    }
};

int main()
{
    Solution solution;
    std::vector<int> digits = {9, 9};
    std::vector<int> result = solution.plusOne(digits);
    assert((result == std::vector<int>{1, 0, 0}));
}
