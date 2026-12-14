// 118. Pascal's Triangle

#include <assert.h>
#include <stdlib.h>

int **generate(int num_rows, int *return_size, int **return_column_sizes)
{
    int **result = calloc((size_t)num_rows, sizeof(int *));
    assert(result != NULL);
    *return_column_sizes = malloc((size_t)num_rows * sizeof(int));
    assert(*return_column_sizes != NULL);
    for (int i = 0; i < num_rows; i++)
    {
        result[i] = malloc((size_t)(i + 1) * sizeof(int));
        assert(result[i] != NULL);
        (*return_column_sizes)[i] = i + 1;
        for (int j = 0; j <= i; j++)
        {
            if (j == 0 || j == i)
            {
                result[i][j] = 1;
            }
            else
            {
                result[i][j] = result[i - 1][j - 1] + result[i - 1][j];
            }
        }
    }
    *return_size = num_rows;
    return result;
}

int main(void)
{
    int return_size = 0;
    int *column_sizes = NULL;
    int **result = generate(5, &return_size, &column_sizes);
    assert(return_size == 5);
    assert(result[4][2] == 6);
    for (int i = 0; i < return_size; i++)
    {
        free(result[i]);
    }
    free(column_sizes);
    free(result);
    return 0;
}
