#include <limits.h>

unsigned long long factorial_tail_recursive(unsigned int number, unsigned long long result)
{
    if (number < 2)
    {
        return result;
    }
    if (result > ULLONG_MAX / number)
    {
        return 0;
    }
    return factorial_tail_recursive(number - 1, result * number);
}
