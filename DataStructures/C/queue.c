#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *items;
    int capacity;
    int front;
    int size;
} Queue;

int enqueue(Queue *queue, int value)
{
    if (queue->size == queue->capacity)
    {
        int next_capacity = queue->capacity * 2;
        int *expanded = (int *)malloc((size_t)next_capacity * sizeof(int));
        if (expanded == NULL)
        {
            return 0;
        }
        for (int i = 0; i < queue->size; i++)
        {
            expanded[i] = queue->items[(queue->front + i) % queue->capacity];
        }
        free(queue->items);
        queue->items = expanded;
        queue->capacity = next_capacity;
        queue->front = 0;
    }
    int rear = (queue->front + queue->size) % queue->capacity;
    queue->items[rear] = value;
    queue->size++;
    return 1;
}

int dequeue(Queue *queue, int *value)
{
    if (queue->size == 0)
    {
        return 0;
    }
    *value = queue->items[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return 1;
}

int main(void)
{
    Queue queue = {(int *)malloc(4 * sizeof(int)), 4, 0, 0};
    int value;
    enqueue(&queue, 1);
    enqueue(&queue, 2);
    dequeue(&queue, &value);
    printf("%d\n", value);
    free(queue.items);
    return 0;
}
