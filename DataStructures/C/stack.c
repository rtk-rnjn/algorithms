#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *items;
    int size;
    int capacity;
} Stack;

int push(Stack *stack, int value)
{
    if (stack->size == stack->capacity)
    {
        int next_capacity = stack->capacity * 2;
        int *expanded = (int *)realloc(stack->items, (size_t)next_capacity * sizeof(int));
        if (expanded == NULL)
        {
            return 0;
        }
        stack->items = expanded;
        stack->capacity = next_capacity;
    }
    stack->items[stack->size++] = value;
    return 1;
}

int pop(Stack *stack, int *value)
{
    if (stack->size == 0)
    {
        return 0;
    }
    *value = stack->items[--stack->size];
    return 1;
}

int main(void)
{
    Stack stack = {(int *)malloc(4 * sizeof(int)), 0, 4};
    int value;
    push(&stack, 10);
    push(&stack, 20);
    pop(&stack, &value);
    printf("%d\n", value);
    free(stack.items);
    return 0;
}
