#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int from;
    int to;
    int weight;
} WeightedEdge;

int dijkstra(int vertices, const WeightedEdge edges[], size_t edge_count, int source, long long distances[])
{
    if (vertices <= 0 || source < 0 || source >= vertices) return 0;
    for (size_t i = 0; i < edge_count; ++i)
    {
        if (edges[i].from < 0 || edges[i].from >= vertices ||
            edges[i].to < 0 || edges[i].to >= vertices || edges[i].weight < 0)
            return 0;
    }

    const long long infinity = LLONG_MAX / 4;
    int *visited = calloc((size_t)vertices, sizeof(int));
    if (visited == NULL) return 0;
    for (int i = 0; i < vertices; ++i) distances[i] = infinity;
    distances[source] = 0;

    for (int step = 0; step < vertices; ++step)
    {
        int current = -1;
        for (int vertex = 0; vertex < vertices; ++vertex)
            if (!visited[vertex] &&
                (current == -1 || distances[vertex] < distances[current]))
                current = vertex;
        if (current == -1 || distances[current] == infinity) break;
        visited[current] = 1;
        for (size_t i = 0; i < edge_count; ++i)
        {
            if (edges[i].from == current &&
                distances[current] + edges[i].weight < distances[edges[i].to])
                distances[edges[i].to] = distances[current] + edges[i].weight;
        }
    }
    free(visited);
    return 1;
}

int main(void)
{
    const WeightedEdge edges[] = {{0, 1, 4}, {0, 2, 1}, {2, 1, 2}, {1, 3, 1}};
    long long distances[5];
    if (!dijkstra(5, edges, sizeof(edges) / sizeof(edges[0]), 0, distances)) return 1;
    for (int i = 0; i < 5; ++i)
        if (distances[i] == LLONG_MAX / 4) printf("INF ");
        else printf("%lld ", distances[i]);
    printf("\n");
    return 0;
}
