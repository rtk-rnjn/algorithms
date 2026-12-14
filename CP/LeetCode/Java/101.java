// 101. Symmetric Tree

final class Solution {
    static class TreeNode {
        private int val;
        private TreeNode left;
        private TreeNode right;

        TreeNode(final int nodeValue) {
            this.val = nodeValue;
        }
    }

    public boolean isSymmetric(final TreeNode root) {
        return root == null || same(root.left, root.right);
    }

    private boolean same(final TreeNode left, final TreeNode right) {
        if (left == null || right == null) {
            return left == right;
        }
        return left.val == right.val
                && same(left.left, right.right)
                && same(left.right, right.left);
    }
}
