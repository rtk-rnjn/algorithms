#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static bool is_sorted(const int values[], size_t size)
{
    for (size_t i = 1; i < size; i++)
    {
        if (values[i - 1] > values[i])
        {
            return false;
        }
    }
    return true;
}

void bogobogo_sort(int values[], size_t size)
{
    while (!is_sorted(values, size))
    {
        for (size_t i = size; i > 1; i--)
        {
            size_t other = (size_t)rand() % i;
            int temporary = values[i - 1];
            values[i - 1] = values[other];
            values[other] = temporary;
        }
    }
}

int main(void)
{
    int values[] = {2, 1};
    const size_t size = sizeof(values) / sizeof(values[0]);
    srand(1);
    bogobogo_sort(values, size);
    printf("%d %d\n", values[0], values[1]);
    return 0;
}
