#include <limits.h>
#include <stdio.h>

typedef struct
{
    int from;
    int to;
    int weight;
} WeightedEdge;

int bellman_ford(int vertices, const WeightedEdge edges[], size_t edge_count, int source,
                 long long distances[])
{
    if (vertices <= 0 || source < 0 || source >= vertices) return 0;
    for (size_t i = 0; i < edge_count; ++i)
        if (edges[i].from < 0 || edges[i].from >= vertices ||
            edges[i].to < 0 || edges[i].to >= vertices)
            return 0;

    const long long infinity = LLONG_MAX / 4;
    for (int i = 0; i < vertices; ++i) distances[i] = infinity;
    distances[source] = 0;
    for (int pass = 0; pass < vertices - 1; ++pass)
    {
        int changed = 0;
        for (size_t i = 0; i < edge_count; ++i)
        {
            const WeightedEdge edge = edges[i];
            if (distances[edge.from] != infinity &&
                distances[edge.from] + edge.weight < distances[edge.to])
            {
                distances[edge.to] = distances[edge.from] + edge.weight;
                changed = 1;
            }
        }
        if (!changed) break;
    }
    for (size_t i = 0; i < edge_count; ++i)
    {
        const WeightedEdge edge = edges[i];
        if (distances[edge.from] != infinity &&
            distances[edge.from] + edge.weight < distances[edge.to])
            return -1;
    }
    return 1;
}

int main(void)
{
    const WeightedEdge edges[] = {{0, 1, 4}, {0, 2, 5}, {1, 2, -2}, {2, 3, 3}};
    long long distances[4];
    int result = bellman_ford(4, edges, sizeof(edges) / sizeof(edges[0]), 0, distances);
    printf("%d: ", result);
    for (int i = 0; i < 4; ++i) printf("%lld ", distances[i]);
    printf("\n");
    return 0;
}
