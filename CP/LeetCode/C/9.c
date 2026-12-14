// 9. Palindrome Number

#include <assert.h>
#include <stdbool.h>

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

int main(void)
{
    assert(isPalindrome(121));
    assert(!isPalindrome(-121));
    return 0;
}
