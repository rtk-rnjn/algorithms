#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *items;
    size_t size;
    size_t capacity;
    int minimum;
} BinaryHeap;

void heap_init(BinaryHeap *heap, int minimum)
{
    *heap = (BinaryHeap){NULL, 0, 0, minimum != 0};
}

void heap_free(BinaryHeap *heap)
{
    free(heap->items);
    *heap = (BinaryHeap){NULL, 0, 0, heap->minimum};
}

static int before(const BinaryHeap *heap, int first, int second)
{
    return heap->minimum ? first < second : first > second;
}

int heap_push(BinaryHeap *heap, int value)
{
    if (heap->size == heap->capacity)
    {
        size_t capacity = heap->capacity == 0 ? 4 : heap->capacity * 2;
        int *items = realloc(heap->items, capacity * sizeof(int));
        if (items == NULL) return 0;
        heap->items = items;
        heap->capacity = capacity;
    }
    size_t child = heap->size++;
    heap->items[child] = value;
    while (child > 0)
    {
        size_t parent = (child - 1) / 2;
        if (!before(heap, heap->items[child], heap->items[parent])) break;
        int temp = heap->items[child];
        heap->items[child] = heap->items[parent];
        heap->items[parent] = temp;
        child = parent;
    }
    return 1;
}

int heap_peek(const BinaryHeap *heap, int *value)
{
    if (heap->size == 0) return 0;
    *value = heap->items[0];
    return 1;
}

int heap_pop(BinaryHeap *heap, int *value)
{
    if (heap->size == 0) return 0;
    *value = heap->items[0];
    heap->items[0] = heap->items[--heap->size];
    size_t parent = 0;
    while (2 * parent + 1 < heap->size)
    {
        size_t child = 2 * parent + 1;
        if (child + 1 < heap->size && before(heap, heap->items[child + 1], heap->items[child])) ++child;
        if (!before(heap, heap->items[child], heap->items[parent])) break;
        int temp = heap->items[child];
        heap->items[child] = heap->items[parent];
        heap->items[parent] = temp;
        parent = child;
    }
    return 1;
}

int main(void)
{
    BinaryHeap heap;
    int value;
    heap_init(&heap, 1);
    heap_push(&heap, 5);
    heap_push(&heap, 2);
    heap_push(&heap, 8);
    while (heap_pop(&heap, &value)) printf("%d ", value);
    printf("\n");
    heap_free(&heap);
    return 0;
}
