final class StackUsingLinkedList {
    private static final class Node {
        private final int value;
        private final Node next;

        Node(final int nodeValue, final Node following) {
            value = nodeValue;
            next = following;
        }
    }

    private Node top;

    public void push(final int value) {
        top = new Node(value, top);
    }

    public int pop() {
        if (top == null) {
            throw new IllegalStateException("stack is empty");
        }
        final int value = top.value;
        top = top.next;
        return value;
    }

    public static void main(final String[] args) {
        final StackUsingLinkedList stack = new StackUsingLinkedList();
        stack.push(7);
        System.out.println(stack.pop());
    }
}
