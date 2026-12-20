#include <iostream>
#include <vector>

class BinarySearchTree
{
    struct Node
    {
        int value;
        Node *left = nullptr;
        Node *right = nullptr;
        explicit Node(int item) : value(item) {}
    };

    Node *root = nullptr;

    static void inorder(const Node *node, std::vector<int> &values)
    {
        if (node == nullptr) return;
        inorder(node->left, values);
        values.push_back(node->value);
        inorder(node->right, values);
    }

    static void destroy(Node *node)
    {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~BinarySearchTree() { destroy(root); }
    BinarySearchTree() = default;
    BinarySearchTree(const BinarySearchTree &) = delete;
    BinarySearchTree &operator=(const BinarySearchTree &) = delete;

    void insert(int value)
    {
        Node **current = &root;
        while (*current != nullptr)
        {
            if (value == (*current)->value) return;
            current = value < (*current)->value ? &(*current)->left : &(*current)->right;
        }
        *current = new Node(value);
    }

    bool contains(int value) const
    {
        const Node *current = root;
        while (current != nullptr)
        {
            if (value == current->value) return true;
            current = value < current->value ? current->left : current->right;
        }
        return false;
    }

    std::vector<int> inorder() const
    {
        std::vector<int> values;
        inorder(root, values);
        return values;
    }
};

int main()
{
    BinarySearchTree tree;
    for (int value : {5, 3, 7, 3}) tree.insert(value);
    for (int value : tree.inorder()) std::cout << value << " ";
    std::cout << '\n';
}
