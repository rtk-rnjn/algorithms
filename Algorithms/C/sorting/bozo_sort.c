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

void bozo_sort(int values[], size_t size)
{
    while (!is_sorted(values, size))
    {
        size_t left = (size_t)rand() % size;
        size_t right = (size_t)rand() % size;
        int temporary = values[left];
        values[left] = values[right];
        values[right] = temporary;
    }
}

int main(void)
{
    int values[] = {2, 1};
    const size_t size = sizeof(values) / sizeof(values[0]);
    srand(1);
    bozo_sort(values, size);
    printf("%d %d\n", values[0], values[1]);
    return 0;
}
