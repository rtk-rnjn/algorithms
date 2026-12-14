// 160. Intersection of Two Linked Lists

final class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(final int val) { this.val = val; }
    }

    public ListNode getIntersectionNode(ListNode headA, ListNode headB) {
        ListNode left = headA;
        ListNode right = headB;
        while (left != right) {
            left = left == null ? headB : left.next;
            right = right == null ? headA : right.next;
        }
        return left;
    }
}
