#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int value;
    struct Node *next;
} Node;

typedef struct
{
    Node *top;
} Stack;

void push(Stack *stack, int value)
{
    Node *node = (Node *)malloc(sizeof(Node));
    node->value = value;
    node->next = stack->top;
    stack->top = node;
}

int pop(Stack *stack, int *value)
{
    if (stack->top == NULL)
    {
        return 0;
    }
    Node *node = stack->top;
    *value = node->value;
    stack->top = node->next;
    free(node);
    return 1;
}

int main(void)
{
    Stack stack = {NULL};
    int value;
    push(&stack, 3);
    push(&stack, 4);
    pop(&stack, &value);
    printf("%d\n", value);
    return 0;
}
