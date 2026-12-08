#include <stddef.h>
#include <stdio.h>

int sum_of_elements(const int values[], size_t size)
{
    int total = 0;
    for (size_t i = 0; i < size; i++)
    {
        total += values[i];
    }
    return total;
}

int main(void)
{
    const int values[] = {2, 13, 14, 3, 5};
    const size_t size = sizeof(values) / sizeof(values[0]);
    printf("Sum of all elements is: %d\n", sum_of_elements(values, size));
    return 0;
}
