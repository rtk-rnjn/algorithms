#include <stddef.h>
#include <stdio.h>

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

int main(void)
{
    int values[] = {1, 2, 3, 4, 5};
    const size_t size = sizeof(values) / sizeof(values[0]);
    reverse_array(values, size);
    for (size_t i = 0; i < size; i++)
    {
        printf("%d%c", values[i], i + 1 == size ? '\n' : ' ');
    }
    return 0;
}
