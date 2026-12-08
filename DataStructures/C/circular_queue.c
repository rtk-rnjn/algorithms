#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *items;
    int capacity;
    int front;
    int size;
} CircularQueue;

int enqueue(CircularQueue *queue, int value)
{
    if (queue->size == queue->capacity)
    {
        return 0;
    }
    int rear = (queue->front + queue->size) % queue->capacity;
    queue->items[rear] = value;
    queue->size++;
    return 1;
}

int dequeue(CircularQueue *queue, int *value)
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
    int values[3] = {0};
    CircularQueue queue = {values, 3, 0, 0};
    int value;
    enqueue(&queue, 10);
    enqueue(&queue, 20);
    dequeue(&queue, &value);
    printf("%d\n", value);
    return 0;
}
