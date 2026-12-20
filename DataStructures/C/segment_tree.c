#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    long long *tree;
    size_t size;
} SegmentTree;

static void build(SegmentTree *segment, const int *values, size_t node, size_t left, size_t right)
{
    if (left == right)
    {
        segment->tree[node] = values[left];
        return;
    }
    size_t middle = (left + right) / 2;
    build(segment, values, node * 2, left, middle);
    build(segment, values, node * 2 + 1, middle + 1, right);
    segment->tree[node] = segment->tree[node * 2] + segment->tree[node * 2 + 1];
}

int segment_tree_init(SegmentTree *segment, const int *values, size_t size)
{
    segment->size = size;
    segment->tree = size ? calloc(4 * size, sizeof(long long)) : NULL;
    if (size && segment->tree == NULL) return 0;
    if (size) build(segment, values, 1, 0, size - 1);
    return 1;
}

void segment_tree_free(SegmentTree *segment)
{
    free(segment->tree);
    *segment = (SegmentTree){NULL, 0};
}

static void update(SegmentTree *segment, size_t node, size_t left, size_t right, size_t index, int value)
{
    if (left == right)
    {
        segment->tree[node] = value;
        return;
    }
    size_t middle = (left + right) / 2;
    if (index <= middle) update(segment, node * 2, left, middle, index, value);
    else update(segment, node * 2 + 1, middle + 1, right, index, value);
    segment->tree[node] = segment->tree[node * 2] + segment->tree[node * 2 + 1];
}

int segment_tree_update(SegmentTree *segment, size_t index, int value)
{
    if (index >= segment->size) return 0;
    update(segment, 1, 0, segment->size - 1, index, value);
    return 1;
}

static long long query(const SegmentTree *segment, size_t node, size_t left, size_t right,
                       size_t start, size_t end)
{
    if (start <= left && right <= end) return segment->tree[node];
    size_t middle = (left + right) / 2;
    long long result = 0;
    if (start <= middle) result += query(segment, node * 2, left, middle, start, end);
    if (end > middle) result += query(segment, node * 2 + 1, middle + 1, right, start, end);
    return result;
}

int segment_tree_query(const SegmentTree *segment, size_t start, size_t end, long long *result)
{
    if (start > end || end >= segment->size) return 0;
    *result = query(segment, 1, 0, segment->size - 1, start, end);
    return 1;
}

int main(void)
{
    int values[] = {1, 2, 3, 4};
    SegmentTree tree;
    long long sum;
    if (!segment_tree_init(&tree, values, 4)) return 1;
    segment_tree_query(&tree, 1, 3, &sum);
    printf("%lld\n", sum);
    segment_tree_free(&tree);
    return 0;
}
