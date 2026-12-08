#include <limits.h>
#include <stddef.h>
#include <stdio.h>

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

int main(void)
{
    const int values[] = {4, 5, 6, 7, 45, 8, 9, 8};
    const size_t size = sizeof(values) / sizeof(values[0]);
    printf("Second largest element: %d\n", second_largest(values, size));
    return 0;
}
