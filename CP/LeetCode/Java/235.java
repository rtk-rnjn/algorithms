// 235. Lowest Common Ancestor of a Binary Search Tree

final class Solution {
    static class TreeNode {
        private int val;
        private TreeNode left;
        private TreeNode right;

        TreeNode(final int nodeValue) {
            this.val = nodeValue;
        }
    }

    public TreeNode lowestCommonAncestor(final TreeNode root,
                                         final TreeNode p, final TreeNode q) {
        TreeNode current = root;
        while (current != null) {
            if (p.val < current.val && q.val < current.val) {
                current = current.left;
            } else if (p.val > current.val && q.val > current.val) {
                current = current.right;
            } else {
                return current;
            }
        }
        return null;
    }
}
