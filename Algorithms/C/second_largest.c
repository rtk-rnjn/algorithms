#include <limits.h>
#include <stddef.h>

int second_largest(const int values[], size_t size)
{
    int largest = INT_MIN;
    int second = INT_MIN;
    for (size_t i = 0; i < size; i++)
    {
        if (values[i] > largest)
        {
            second = largest;
            largest = values[i];
        }
        else if (values[i] < largest && values[i] > second)
        {
            second = values[i];
        }
    }
    return second;
}
