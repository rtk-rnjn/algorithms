#include <cassert>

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

int main()
{
    TreeNode root(3);
    TreeNode left(9);
    TreeNode right(20);
    root.left = &left;
    root.right = &right;
    assert(Solution().maxDepth(&root) == 2);
    assert(Solution().maxDepth(nullptr) == 0);
    return 0;
}
