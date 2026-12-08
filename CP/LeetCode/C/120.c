#include <assert.h>
#include <stdlib.h>

int minimumTotal(int **triangle, int triangleSize, int *triangleColumnSize)
{
    if (triangleSize == 0)
    {
        return 0;
    }
    int lastRowSize = triangleColumnSize[triangleSize - 1];
    int *totals = (int *)malloc((size_t)lastRowSize * sizeof(int));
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

int main(void)
{
    int row0[] = {2};
    int row1[] = {3, 4};
    int row2[] = {6, 5, 7};
    int row3[] = {4, 1, 8, 3};
    int *triangle[] = {row0, row1, row2, row3};
    int columnSizes[] = {1, 2, 3, 4};
    assert(minimumTotal(triangle, 4, columnSizes) == 11);
    assert(minimumTotal(NULL, 0, NULL) == 0);
    return 0;
}
