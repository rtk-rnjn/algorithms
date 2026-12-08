final class QueueUsingLinkedList {
    private static final class Node {
        private final int value;
        private Node next;

        Node(final int nodeValue) {
            value = nodeValue;
        }
    }

    private Node front;
    private Node rear;

    public void enqueue(final int value) {
        final Node node = new Node(value);
        if (rear == null) {
            front = node;
        } else {
            rear.next = node;
        }
        rear = node;
    }

    public int dequeue() {
        if (front == null) {
            throw new IllegalStateException("queue is empty");
        }
        final int value = front.value;
        front = front.next;
        if (front == null) {
            rear = null;
        }
        return value;
    }

    public static void main(final String[] args) {
        final QueueUsingLinkedList queue = new QueueUsingLinkedList();
        queue.enqueue(5);
        System.out.println(queue.dequeue());
    }
}
