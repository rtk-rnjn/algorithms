// 226. Invert Binary Tree

final class Solution {
    static class TreeNode {
        private int val;
        private TreeNode left;
        private TreeNode right;

        TreeNode(final int nodeValue) {
            this.val = nodeValue;
        }
    }

    public TreeNode invertTree(final TreeNode root) {
        if (root == null) {
            return null;
        }
        final TreeNode left = invertTree(root.right);
        final TreeNode right = invertTree(root.left);
        root.left = left;
        root.right = right;
        return root;
    }
}
