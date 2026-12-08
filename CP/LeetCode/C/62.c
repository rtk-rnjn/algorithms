#include <stdlib.h>

int uniquePaths(int rows, int columns)
{
    if (rows <= 0 || columns <= 0)
    {
        return 0;
    }
    long long *paths = malloc((size_t)columns * sizeof(long long));
    for (int column = 0; column < columns; column++)
    {
        paths[column] = 1;
    }
    for (int row = 1; row < rows; row++)
    {
        for (int column = 1; column < columns; column++)
        {
            paths[column] += paths[column - 1];
        }
    }
    int result = (int)paths[columns - 1];
    free(paths);
    return result;
}
