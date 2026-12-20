#include <limits.h>
#include <stdio.h>

int floyd_warshall(long long *distances, size_t vertices)
{
    const long long infinity = LLONG_MAX / 4;
    for (size_t middle = 0; middle < vertices; ++middle)
        for (size_t start = 0; start < vertices; ++start)
        {
            long long first = distances[start * vertices + middle];
            if (first == infinity) continue;
            for (size_t end = 0; end < vertices; ++end)
            {
                long long second = distances[middle * vertices + end];
                if (second == infinity) continue;
                long long candidate = first + second;
                if (candidate < distances[start * vertices + end])
                    distances[start * vertices + end] = candidate;
            }
        }
    for (size_t vertex = 0; vertex < vertices; ++vertex)
        if (distances[vertex * vertices + vertex] < 0) return 0;
    return 1;
}

int main(void)
{
    const long long infinity = LLONG_MAX / 4;
    long long distances[3][3] = {
        {0, 3, infinity},
        {infinity, 0, 2},
        {1, infinity, 0},
    };
    floyd_warshall(&distances[0][0], 3);
    for (int row = 0; row < 3; ++row)
    {
        for (int column = 0; column < 3; ++column)
            if (distances[row][column] == infinity) printf("INF ");
            else printf("%lld ", distances[row][column]);
        printf("\n");
    }
    return 0;
}
