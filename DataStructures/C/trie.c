#include <stdio.h>
#include <stdlib.h>

typedef struct TrieNode
{
    struct TrieNode *children[256];
    int terminal;
} TrieNode;

static TrieNode *new_node(void)
{
    return calloc(1, sizeof(TrieNode));
}

static void destroy(TrieNode *node)
{
    if (node == NULL) return;
    for (size_t i = 0; i < 256; ++i) destroy(node->children[i]);
    free(node);
}

int trie_insert(TrieNode **root, const char *word)
{
    if (*root == NULL)
    {
        *root = new_node();
        if (*root == NULL) return 0;
    }
    TrieNode *node = *root;
    for (const unsigned char *character = (const unsigned char *)word; *character; ++character)
    {
        if (node->children[*character] == NULL)
        {
            node->children[*character] = new_node();
            if (node->children[*character] == NULL) return 0;
        }
        node = node->children[*character];
    }
    node->terminal = 1;
    return 1;
}

static const TrieNode *find(const TrieNode *root, const char *text)
{
    const TrieNode *node = root;
    for (const unsigned char *character = (const unsigned char *)text; *character; ++character)
    {
        if (node == NULL || node->children[*character] == NULL) return NULL;
        node = node->children[*character];
    }
    return node;
}

int trie_search(const TrieNode *root, const char *word)
{
    const TrieNode *node = find(root, word);
    return node != NULL && node->terminal;
}

int trie_starts_with(const TrieNode *root, const char *prefix)
{
    return find(root, prefix) != NULL;
}

int main(void)
{
    TrieNode *root = NULL;
    trie_insert(&root, "tree");
    printf("%d %d\n", trie_search(root, "tree"), trie_starts_with(root, "tr"));
    destroy(root);
    return 0;
}
