#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int value;
    struct Node *next;
} Node;

typedef struct
{
    Node *front;
    Node *rear;
} Queue;

void enqueue(Queue *queue, int value)
{
    Node *node = (Node *)malloc(sizeof(Node));
    node->value = value;
    node->next = NULL;
    if (queue->rear == NULL)
    {
        queue->front = node;
    }
    else
    {
        queue->rear->next = node;
    }
    queue->rear = node;
}

int dequeue(Queue *queue, int *value)
{
    if (queue->front == NULL)
    {
        return 0;
    }
    Node *node = queue->front;
    *value = node->value;
    queue->front = node->next;
    if (queue->front == NULL)
    {
        queue->rear = NULL;
    }
    free(node);
    return 1;
}

int main(void)
{
    Queue queue = {NULL, NULL};
    int value;
    enqueue(&queue, 6);
    enqueue(&queue, 7);
    dequeue(&queue, &value);
    printf("%d\n", value);
    return 0;
}
