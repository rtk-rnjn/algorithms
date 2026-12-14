// 7. Reverse Integer

#include <cassert>
#include <climits>

class Solution
{
public:
    int reverse(int value)
    {
        int result = 0;
        while (value != 0)
        {
            int digit = value % 10;
            value /= 10;
            if (result > INT_MAX / 10 ||
                (result == INT_MAX / 10 && digit > 7))
            {
                return 0;
            }
            if (result < INT_MIN / 10 ||
                (result == INT_MIN / 10 && digit < -8))
            {
                return 0;
            }
            result = result * 10 + digit;
        }
        return result;
    }
};

int main()
{
    Solution solution;
    assert(solution.reverse(123) == 321);
    assert(solution.reverse(-123) == -321);
}
