// 101. Symmetric Tree

final class Solution {
    static class TreeNode {
        int val;
        TreeNode left;
        TreeNode right;
        TreeNode(final int val) { this.val = val; }
    }

    public boolean isSymmetric(final TreeNode root) {
        return root == null || same(root.left, root.right);
    }

    private boolean same(final TreeNode left, final TreeNode right) {
        if (left == null || right == null) return left == right;
        return left.val == right.val
                && same(left.left, right.right)
                && same(left.right, right.left);
    }
}
