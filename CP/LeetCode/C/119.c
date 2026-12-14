// 119. Pascal's Triangle II

#include <assert.h>
#include <stdlib.h>

int *getRow(int row_index, int *return_size)
{
    int *row = malloc((size_t)(row_index + 1) * sizeof(int));
    assert(row != NULL);
    row[0] = 1;
    for (int i = 1; i <= row_index; i++)
    {
        for (int j = i - 1; j > 0; j--)
        {
            row[j] += row[j - 1];
        }
        row[i] = 1;
    }
    *return_size = row_index + 1;
    return row;
}

int main(void)
{
    int return_size = 0;
    int *row = getRow(3, &return_size);
    assert(return_size == 4);
    assert(row[0] == 1 && row[1] == 3 && row[2] == 3 && row[3] == 1);
    free(row);
    return 0;
}
