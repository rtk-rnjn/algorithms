// 101. Symmetric Tree
struct TreeNode {int val;TreeNode*left;TreeNode*right;TreeNode(int x=0):val(x),left(nullptr),right(nullptr){}};
class Solution {
public:
    bool isSymmetric(TreeNode*root){return !root||same(root->left,root->right);}
private:
    bool same(TreeNode*left,TreeNode*right){if(!left||!right)return left==right;return left->val==right->val&&same(left->left,right->right)&&same(left->right,right->left);}
};
