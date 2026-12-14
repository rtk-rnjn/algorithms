// 9. Palindrome Number

#include <cassert>

class Solution
{
public:
    bool isPalindrome(int value)
    {
        if (value < 0 || (value % 10 == 0 && value != 0))
        {
            return false;
        }
        int reversed = 0;
        while (value > reversed)
        {
            reversed = reversed * 10 + value % 10;
            value /= 10;
        }
        return value == reversed || value == reversed / 10;
    }
};

int main()
{
    Solution solution;
    assert(solution.isPalindrome(121));
    assert(!solution.isPalindrome(-121));
}
