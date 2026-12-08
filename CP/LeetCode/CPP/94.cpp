#include <cassert>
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
        values.push_back(node->val);
        traverse(node->right, values);
    }

public:
    std::vector<int> inorderTraversal(TreeNode *root)
    {
        std::vector<int> values;
        traverse(root, values);
        return values;
    }
};

int main()
{
    TreeNode root(1);
    TreeNode right(2);
    TreeNode right_left(3);
    root.right = &right;
    right.left = &right_left;
    assert(Solution().inorderTraversal(&root) == std::vector<int>({1, 3, 2}));
    return 0;
}
