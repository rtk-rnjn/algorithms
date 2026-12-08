#include <limits.h>
#include <stddef.h>

int largest_element(const int values[], size_t size)
{
    if (size == 0)
    {
        return INT_MIN;
    }
    int largest = values[0];
    for (size_t i = 1; i < size; i++)
    {
        if (values[i] > largest)
        {
            largest = values[i];
        }
    }
    return largest;
}
