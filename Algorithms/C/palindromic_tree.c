#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Transition
{
    unsigned char character;
    size_t destination;
    struct Transition *next;
} Transition;

typedef struct
{
    ptrdiff_t length;
    size_t suffix_link;
    Transition *edges;
} PalindromeNode;

typedef struct
{
    char *text;
    size_t text_length;
    PalindromeNode *nodes;
    size_t node_count;
    size_t last;
    size_t longest_node;
    size_t longest_end;
} PalindromicTree;

void palindromic_tree_free(PalindromicTree *tree);

static Transition *find_transition(const PalindromeNode *node, unsigned char character)
{
    for (Transition *edge = node->edges; edge != NULL; edge = edge->next)
        if (edge->character == character) return edge;
    return NULL;
}

static int add_transition(PalindromeNode *node, unsigned char character, size_t destination)
{
    Transition *edge = malloc(sizeof(Transition));
    if (edge == NULL) return 0;
    *edge = (Transition){character, destination, node->edges};
    node->edges = edge;
    return 1;
}

static int can_extend(const PalindromicTree *tree, size_t position, size_t node, unsigned char character)
{
    ptrdiff_t preceding = (ptrdiff_t)position - 1 - tree->nodes[node].length;
    return preceding >= 0 && tree->text[preceding] == (char)character;
}

static int add_character(PalindromicTree *tree, unsigned char character)
{
    size_t position = tree->text_length;
    size_t current = tree->last;
    while (!can_extend(tree, position, current, character))
        current = tree->nodes[current].suffix_link;

    Transition *existing = find_transition(&tree->nodes[current], character);
    if (existing != NULL)
    {
        tree->last = existing->destination;
        ++tree->text_length;
        return 1;
    }

    size_t node = tree->node_count++;
    tree->nodes[node].length = tree->nodes[current].length + 2;
    tree->nodes[node].suffix_link = 1;
    tree->nodes[node].edges = NULL;
    if (!add_transition(&tree->nodes[current], character, node)) return 0;
    if (tree->nodes[node].length > 1)
    {
        size_t suffix = tree->nodes[current].suffix_link;
        while (!can_extend(tree, position, suffix, character))
            suffix = tree->nodes[suffix].suffix_link;
        Transition *link = find_transition(&tree->nodes[suffix], character);
        if (link == NULL) return 0;
        tree->nodes[node].suffix_link = link->destination;
    }
    tree->last = node;
    if (tree->nodes[node].length > tree->nodes[tree->longest_node].length)
    {
        tree->longest_node = node;
        tree->longest_end = position;
    }
    ++tree->text_length;
    return 1;
}

int palindromic_tree_build(PalindromicTree *tree, const char *text)
{
    size_t size = strlen(text);
    *tree = (PalindromicTree){0};
    tree->text = malloc(size + 1);
    tree->nodes = calloc(size + 2, sizeof(PalindromeNode));
    if (tree->text == NULL || tree->nodes == NULL)
    {
        free(tree->text);
        free(tree->nodes);
        *tree = (PalindromicTree){0};
        return 0;
    }
    memcpy(tree->text, text, size + 1);
    tree->node_count = 2;
    tree->nodes[0].length = -1;
    tree->nodes[0].suffix_link = 0;
    tree->nodes[1].length = 0;
    tree->nodes[1].suffix_link = 0;
    tree->last = 1;
    tree->longest_node = 1;
    for (size_t i = 0; i < size; ++i)
        if (!add_character(tree, (unsigned char)text[i]))
        {
            palindromic_tree_free(tree);
            return 0;
        }
    return 1;
}

size_t palindromic_tree_distinct_count(const PalindromicTree *tree)
{
    return tree->node_count - 2;
}

const char *palindromic_tree_longest(const PalindromicTree *tree, size_t *length)
{
    *length = (size_t)tree->nodes[tree->longest_node].length;
    if (*length == 0) return tree->text;
    return tree->text + tree->longest_end - *length + 1;
}

void palindromic_tree_free(PalindromicTree *tree)
{
    for (size_t i = 0; i < tree->node_count; ++i)
    {
        Transition *edge = tree->nodes[i].edges;
        while (edge != NULL)
        {
            Transition *next = edge->next;
            free(edge);
            edge = next;
        }
    }
    free(tree->nodes);
    free(tree->text);
    *tree = (PalindromicTree){0};
}

int main(void)
{
    PalindromicTree tree;
    size_t length;
    if (!palindromic_tree_build(&tree, "ababa")) return 1;
    const char *longest = palindromic_tree_longest(&tree, &length);
    printf("%zu %.*s\n", palindromic_tree_distinct_count(&tree), (int)length, longest);
    palindromic_tree_free(&tree);
    return 0;
}
