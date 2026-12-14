# 101. Symmetric Tree


class TreeNode:
    def __init__(self, val: int = 0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right


class Solution:
    def isSymmetric(self, root: TreeNode | None) -> bool:
        def same(left: TreeNode | None, right: TreeNode | None) -> bool:
            if not left or not right:
                return left is right
            return left.val == right.val and same(left.left, right.right) and same(left.right, right.left)

        return root is not None and same(root.left, root.right)
