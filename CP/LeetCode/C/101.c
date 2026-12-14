// 101. Symmetric Tree
#include <stdbool.h>
#include <stddef.h>
struct TreeNode{int val;struct TreeNode*left;struct TreeNode*right;};
static bool same(struct TreeNode*left,struct TreeNode*right){if(!left||!right)return left==right;return left->val==right->val&&same(left->left,right->right)&&same(left->right,right->left);}
bool isSymmetric(struct TreeNode*root){return !root||same(root->left,root->right);}
