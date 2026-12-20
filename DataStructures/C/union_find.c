#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *parent;
    int *rank;
    int size;
    int components;
} UnionFind;

int union_find_init(UnionFind *set, int size)
{
    if (size < 0) return 0;
    set->parent = size ? malloc((size_t)size * sizeof(int)) : NULL;
    set->rank = size ? calloc((size_t)size, sizeof(int)) : NULL;
    if (size && (set->parent == NULL || set->rank == NULL))
    {
        free(set->parent);
        free(set->rank);
        return 0;
    }
    set->size = size;
    set->components = size;
    for (int i = 0; i < size; ++i) set->parent[i] = i;
    return 1;
}

void union_find_free(UnionFind *set)
{
    free(set->parent);
    free(set->rank);
    *set = (UnionFind){NULL, NULL, 0, 0};
}

int union_find_find(UnionFind *set, int item)
{
    if (item < 0 || item >= set->size) return -1;
    if (set->parent[item] != item) set->parent[item] = union_find_find(set, set->parent[item]);
    return set->parent[item];
}

int union_find_union(UnionFind *set, int first, int second)
{
    int root_a = union_find_find(set, first);
    int root_b = union_find_find(set, second);
    if (root_a < 0 || root_b < 0) return -1;
    if (root_a == root_b) return 0;
    if (set->rank[root_a] < set->rank[root_b])
    {
        int temp = root_a;
        root_a = root_b;
        root_b = temp;
    }
    set->parent[root_b] = root_a;
    if (set->rank[root_a] == set->rank[root_b]) ++set->rank[root_a];
    --set->components;
    return 1;
}

int main(void)
{
    UnionFind set;
    if (!union_find_init(&set, 5)) return 1;
    union_find_union(&set, 0, 1);
    printf("%d %d\n", union_find_find(&set, 0) == union_find_find(&set, 1), set.components);
    union_find_free(&set);
    return 0;
}
