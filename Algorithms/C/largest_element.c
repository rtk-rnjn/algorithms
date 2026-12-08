#include <limits.h>
#include <stddef.h>
#include <stdio.h>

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

int main(void)
{
    const int values[] = {-1, -11, 5, 6, 7, 9};
    const size_t size = sizeof(values) / sizeof(values[0]);
    printf("Largest element: %d\n", largest_element(values, size));
    return 0;
}
