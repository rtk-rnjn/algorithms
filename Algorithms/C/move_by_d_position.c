#include <stddef.h>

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
