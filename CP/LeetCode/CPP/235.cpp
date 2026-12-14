// 235. Lowest Common Ancestor of a Binary Search Tree
struct TreeNode {int val;TreeNode*left;TreeNode*right;TreeNode(int x=0):val(x),left(nullptr),right(nullptr){}};
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode*root,TreeNode*p,TreeNode*q){
        while(root){if(p->val<root->val&&q->val<root->val)root=root->left;else if(p->val>root->val&&q->val>root->val)root=root->right;else return root;}return nullptr;
    }
};
