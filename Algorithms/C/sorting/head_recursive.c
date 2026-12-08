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

int main(void)
{
    const int values[] = {4, 5, 6, 7, 8, 9};
    const size_t size = sizeof(values) / sizeof(values[0]);
    print_head_recursive(values, size, 0);
    return 0;
}
