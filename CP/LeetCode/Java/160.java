// 160. Intersection of Two Linked Lists

final class Solution {
    static class ListNode {
        private int val;
        private ListNode next;

        ListNode(final int nodeValue) {
            this.val = nodeValue;
        }
    }

    public ListNode getIntersectionNode(final ListNode headA, final ListNode headB) {
        ListNode left = headA;
        ListNode right = headB;
        while (left != right) {
            left = left == null ? headB : left.next;
            right = right == null ? headA : right.next;
        }
        return left;
    }
}
