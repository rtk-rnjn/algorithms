#include <stddef.h>

int sum_of_elements(const int values[], size_t size)
{
    int total = 0;
    for (size_t i = 0; i < size; i++)
    {
        total += values[i];
    }
    return total;
}
