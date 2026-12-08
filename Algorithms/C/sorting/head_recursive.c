#include <stdio.h>
#include <stddef.h>

void print_head_recursive(const int values[], size_t size, size_t index)
{
    if (index == size)
    {
        return;
    }
    printf("%d\n", values[index]);
    print_head_recursive(values, size, index + 1);
}
