#include <stddef.h>
#include <stdio.h>

static void reverse_range(int values[], size_t left, size_t right)
{
    while (left < right)
    {
        int temporary = values[left];
        values[left++] = values[right];
        values[right--] = temporary;
    }
}

void move_by_d_position(int values[], size_t size, size_t distance)
{
    if (size == 0)
    {
        return;
    }
    distance %= size;
    if (distance > 0)
    {
        reverse_range(values, 0, distance - 1);
    }
    reverse_range(values, distance, size - 1);
    reverse_range(values, 0, size - 1);
}

int main(void)
{
    int values[] = {1, 2, 3, 4, 5};
    const size_t size = sizeof(values) / sizeof(values[0]);
    move_by_d_position(values, size, 2);
    for (size_t i = 0; i < size; i++)
    {
        printf("%d%c", values[i], i + 1 == size ? '\n' : ' ');
    }
    return 0;
}
