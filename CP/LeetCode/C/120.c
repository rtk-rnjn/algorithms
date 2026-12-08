#include <stdlib.h>

int minimumTotal(int **triangle, int triangleSize, int *triangleColumnSize)
{
    if (triangleSize == 0)
    {
        return 0;
    }
    int lastRowSize = triangleColumnSize[triangleSize - 1];
    int *totals = malloc((size_t)lastRowSize * sizeof(int));
    for (int column = 0; column < lastRowSize; column++)
    {
        totals[column] = triangle[triangleSize - 1][column];
    }
    for (int row = triangleSize - 2; row >= 0; row--)
    {
        for (int column = 0; column < triangleColumnSize[row]; column++)
        {
            int left = totals[column];
            int right = totals[column + 1];
            totals[column] = triangle[row][column] + (left < right ? left : right);
        }
    }
    int result = totals[0];
    free(totals);
    return result;
}
