// 226. Invert Binary Tree

final class Solution {
    static class TreeNode {
        int val;
        TreeNode left;
        TreeNode right;
        TreeNode(final int val) { this.val = val; }
    }

    public TreeNode invertTree(final TreeNode root) {
        if (root == null) return null;
        final TreeNode left = invertTree(root.right);
        final TreeNode right = invertTree(root.left);
        root.left = left;
        root.right = right;
        return root;
    }
}
