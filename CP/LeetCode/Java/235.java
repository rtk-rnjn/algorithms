// 235. Lowest Common Ancestor of a Binary Search Tree

final class Solution {
    static class TreeNode {
        int val;
        TreeNode left;
        TreeNode right;
        TreeNode(final int val) { this.val = val; }
    }

    public TreeNode lowestCommonAncestor(final TreeNode root,
                                         final TreeNode p, final TreeNode q) {
        TreeNode current = root;
        while (current != null) {
            if (p.val < current.val && q.val < current.val) current = current.left;
            else if (p.val > current.val && q.val > current.val) current = current.right;
            else return current;
        }
        return null;
    }
}
