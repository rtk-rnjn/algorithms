#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    long long *tree;
    size_t size;
} FenwickTree;

int fenwick_tree_init(FenwickTree *fenwick, size_t size)
{
    fenwick->tree = calloc(size + 1, sizeof(long long));
    if (fenwick->tree == NULL) return 0;
    fenwick->size = size;
    return 1;
}

void fenwick_tree_free(FenwickTree *fenwick)
{
    free(fenwick->tree);
    *fenwick = (FenwickTree){NULL, 0};
}

int fenwick_tree_add(FenwickTree *fenwick, size_t index, long long delta)
{
    if (index >= fenwick->size) return 0;
    for (size_t i = index + 1; i <= fenwick->size; i += i & (~i + 1)) fenwick->tree[i] += delta;
    return 1;
}

int fenwick_tree_prefix_sum(const FenwickTree *fenwick, size_t end, long long *result)
{
    if (end >= fenwick->size) return 0;
    *result = 0;
    for (size_t i = end + 1; i > 0; i -= i & (~i + 1)) *result += fenwick->tree[i];
    return 1;
}

int fenwick_tree_range_sum(const FenwickTree *fenwick, size_t start, size_t end, long long *result)
{
    if (start > end || end >= fenwick->size) return 0;
    long long before = 0;
    fenwick_tree_prefix_sum(fenwick, end, result);
    if (start > 0) fenwick_tree_prefix_sum(fenwick, start - 1, &before);
    *result -= before;
    return 1;
}

int main(void)
{
    FenwickTree tree;
    long long sum;
    fenwick_tree_init(&tree, 4);
    fenwick_tree_add(&tree, 0, 1);
    fenwick_tree_add(&tree, 1, 2);
    fenwick_tree_add(&tree, 2, 3);
    fenwick_tree_add(&tree, 3, 4);
    fenwick_tree_range_sum(&tree, 1, 3, &sum);
    printf("%lld\n", sum);
    fenwick_tree_free(&tree);
    return 0;
}
