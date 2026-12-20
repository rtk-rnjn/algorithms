#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int value;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct
{
    Node *root;
} BinarySearchTree;

static void destroy(Node *node)
{
    if (node == NULL) return;
    destroy(node->left);
    destroy(node->right);
    free(node);
}

void bst_free(BinarySearchTree *tree)
{
    destroy(tree->root);
    tree->root = NULL;
}

int bst_insert(BinarySearchTree *tree, int value)
{
    Node **current = &tree->root;
    while (*current != NULL)
    {
        if (value == (*current)->value) return 1;
        current = value < (*current)->value ? &(*current)->left : &(*current)->right;
    }
    *current = malloc(sizeof(Node));
    if (*current == NULL) return 0;
    **current = (Node){value, NULL, NULL};
    return 1;
}

int bst_contains(const BinarySearchTree *tree, int value)
{
    const Node *current = tree->root;
    while (current != NULL)
    {
        if (value == current->value) return 1;
        current = value < current->value ? current->left : current->right;
    }
    return 0;
}

static void inorder(const Node *node)
{
    if (node == NULL) return;
    inorder(node->left);
    printf("%d ", node->value);
    inorder(node->right);
}

int main(void)
{
    BinarySearchTree tree = {NULL};
    bst_insert(&tree, 5);
    bst_insert(&tree, 3);
    bst_insert(&tree, 7);
    inorder(tree.root);
    printf("\n");
    bst_free(&tree);
    return 0;
}
