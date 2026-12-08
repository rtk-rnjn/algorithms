#include <stdio.h>

#define CAPACITY 8

typedef struct
{
    int items[CAPACITY];
    int front;
    int size;
} Deque;

int add_front(Deque *deque, int value)
{
    if (deque->size == CAPACITY)
    {
        return 0;
    }
    deque->front = (deque->front - 1 + CAPACITY) % CAPACITY;
    deque->items[deque->front] = value;
    deque->size++;
    return 1;
}

int add_rear(Deque *deque, int value)
{
    if (deque->size == CAPACITY)
    {
        return 0;
    }
    int rear = (deque->front + deque->size) % CAPACITY;
    deque->items[rear] = value;
    deque->size++;
    return 1;
}

int remove_front(Deque *deque, int *value)
{
    if (deque->size == 0)
    {
        return 0;
    }
    *value = deque->items[deque->front];
    deque->front = (deque->front + 1) % CAPACITY;
    deque->size--;
    return 1;
}

int remove_rear(Deque *deque, int *value)
{
    if (deque->size == 0)
    {
        return 0;
    }
    int rear = (deque->front + deque->size - 1) % CAPACITY;
    *value = deque->items[rear];
    deque->size--;
    return 1;
}

int main(void)
{
    Deque deque = {{0}, 0, 0};
    int value;
    add_front(&deque, 2);
    add_rear(&deque, 3);
    remove_front(&deque, &value);
    printf("%d\n", value);
    return 0;
}
