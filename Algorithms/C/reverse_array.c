#include <stddef.h>

void reverse_array(int values[], size_t size)
{
    for (size_t left = 0, right = size; left < right; left++)
    {
        right--;
        if (left >= right)
        {
            break;
        }
        int temporary = values[left];
        values[left] = values[right];
        values[right] = temporary;
    }
}
