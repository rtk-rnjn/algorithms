// 83. Remove Duplicates from Sorted List

final class Solution {
    static class ListNode {
        int val;
        ListNode next;
        ListNode(final int val) { this.val = val; }
    }

    public ListNode deleteDuplicates(ListNode head) {
        ListNode current = head;
        while (current != null && current.next != null) {
            if (current.val == current.next.val) current.next = current.next.next;
            else current = current.next;
        }
        return head;
    }
}
