#include <vector>

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int value = 0) : val(value), left(nullptr), right(nullptr)
    {
    }
};
class Solution
{
    void traverse(TreeNode *node, std::vector<int> &values)
    {
        if (node == nullptr) return;
        traverse(node->left, values);
        traverse(node->right, values);
        values.push_back(node->val);
    }

public:
    std::vector<int> postorderTraversal(TreeNode *root)
    {
        std::vector<int> values;
        traverse(root, values);
        return values;
    }
};
