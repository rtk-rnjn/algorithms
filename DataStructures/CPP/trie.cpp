#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

class Trie
{
    struct Node
    {
        std::unordered_map<char, std::unique_ptr<Node>> children;
        bool terminal = false;
    };
    Node root;

    const Node *find(const std::string &text) const
    {
        const Node *node = &root;
        for (char character : text)
        {
            auto child = node->children.find(character);
            if (child == node->children.end()) return nullptr;
            node = child->second.get();
        }
        return node;
    }

public:
    void insert(const std::string &word)
    {
        Node *node = &root;
        for (char character : word)
        {
            auto &child = node->children[character];
            if (!child) child = std::make_unique<Node>();
            node = child.get();
        }
        node->terminal = true;
    }

    bool search(const std::string &word) const
    {
        const Node *node = find(word);
        return node != nullptr && node->terminal;
    }

    bool startsWith(const std::string &prefix) const { return find(prefix) != nullptr; }
};

int main()
{
    Trie trie;
    trie.insert("tree");
    std::cout << trie.search("tree") << " " << trie.startsWith("tr") << '\n';
}
