// 226. Invert Binary Tree
struct TreeNode {int val;TreeNode*left;TreeNode*right;TreeNode(int x=0):val(x),left(nullptr),right(nullptr){}};
class Solution {
public:
    TreeNode* invertTree(TreeNode*root){if(!root)return nullptr;TreeNode*left=invertTree(root->right);TreeNode*right=invertTree(root->left);root->left=left;root->right=right;return root;}
};
