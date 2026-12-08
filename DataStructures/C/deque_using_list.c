#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int value;
    struct Node *previous;
    struct Node *next;
} Node;

typedef struct
{
    Node *front;
    Node *rear;
} Deque;

void add_front(Deque *deque, int value)
{
    Node *node = (Node *)malloc(sizeof(Node));
    node->value = value;
    node->previous = NULL;
    node->next = deque->front;
    if (deque->front != NULL)
    {
        deque->front->previous = node;
    }
    else
    {
        deque->rear = node;
    }
    deque->front = node;
}

void add_rear(Deque *deque, int value)
{
    Node *node = (Node *)malloc(sizeof(Node));
    node->value = value;
    node->next = NULL;
    node->previous = deque->rear;
    if (deque->rear != NULL)
    {
        deque->rear->next = node;
    }
    else
    {
        deque->front = node;
    }
    deque->rear = node;
}

int remove_front(Deque *deque, int *value)
{
    if (deque->front == NULL)
    {
        return 0;
    }
    Node *node = deque->front;
    *value = node->value;
    deque->front = node->next;
    if (deque->front != NULL)
    {
        deque->front->previous = NULL;
    }
    else
    {
        deque->rear = NULL;
    }
    free(node);
    return 1;
}

int main(void)
{
    Deque deque = {NULL, NULL};
    int value;
    add_front(&deque, 4);
    add_rear(&deque, 5);
    remove_front(&deque, &value);
    printf("%d\n", value);
    return 0;
}
