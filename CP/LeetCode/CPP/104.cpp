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
public:
    int maxDepth(TreeNode *root)
    {
        if (root == nullptr) return 0;
        const int left = maxDepth(root->left);
        const int right = maxDepth(root->right);
        return 1 + (left > right ? left : right);
    }
};
