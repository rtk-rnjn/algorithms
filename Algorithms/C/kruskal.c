#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int from;
    int to;
    int weight;
} WeightedEdge;

typedef struct
{
    int *parent;
    int *rank;
    int size;
} DisjointSet;

static int compare_edges(const void *first, const void *second)
{
    int a = ((const WeightedEdge *)first)->weight;
    int b = ((const WeightedEdge *)second)->weight;
    return (a > b) - (a < b);
}

static int find(DisjointSet *set, int item)
{
    if (set->parent[item] != item) set->parent[item] = find(set, set->parent[item]);
    return set->parent[item];
}

static int unite(DisjointSet *set, int first, int second)
{
    int root_a = find(set, first), root_b = find(set, second);
    if (root_a == root_b) return 0;
    if (set->rank[root_a] < set->rank[root_b])
    {
        int temp = root_a;
        root_a = root_b;
        root_b = temp;
    }
    set->parent[root_b] = root_a;
    if (set->rank[root_a] == set->rank[root_b]) ++set->rank[root_a];
    return 1;
}

int kruskal(int vertices, const WeightedEdge edges[], size_t edge_count,
            WeightedEdge selected[], size_t selected_capacity, size_t *selected_count)
{
    if (vertices < 0) return 0;
    if (selected_capacity < (size_t)(vertices > 0 ? vertices - 1 : 0)) return 0;
    for (size_t i = 0; i < edge_count; ++i)
        if (edges[i].from < 0 || edges[i].from >= vertices ||
            edges[i].to < 0 || edges[i].to >= vertices)
            return 0;

    WeightedEdge *sorted = edge_count ? malloc(edge_count * sizeof(WeightedEdge)) : NULL;
    DisjointSet set = {NULL, NULL, vertices};
    set.parent = vertices ? malloc((size_t)vertices * sizeof(int)) : NULL;
    set.rank = vertices ? calloc((size_t)vertices, sizeof(int)) : NULL;
    if ((edge_count && sorted == NULL) ||
        (vertices && (set.parent == NULL || set.rank == NULL)))
    {
        free(sorted);
        free(set.parent);
        free(set.rank);
        return 0;
    }
    for (int i = 0; i < vertices; ++i) set.parent[i] = i;
    if (edge_count)
    {
        memcpy(sorted, edges, edge_count * sizeof(WeightedEdge));
        qsort(sorted, edge_count, sizeof(WeightedEdge), compare_edges);
    }

    *selected_count = 0;
    for (size_t i = 0; i < edge_count; ++i)
        if (unite(&set, sorted[i].from, sorted[i].to))
        {
            selected[(*selected_count)++] = sorted[i];
            if (*selected_count == (size_t)(vertices > 0 ? vertices - 1 : 0)) break;
        }
    free(sorted);
    free(set.parent);
    free(set.rank);
    return 1;
}

int main(void)
{
    const WeightedEdge edges[] = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 3}};
    WeightedEdge selected[3];
    size_t count;
    int total = 0;
    if (!kruskal(4, edges, sizeof(edges) / sizeof(edges[0]), selected, 3, &count)) return 1;
    for (size_t i = 0; i < count; ++i) total += selected[i].weight;
    printf("%d\n", total);
    return 0;
}
