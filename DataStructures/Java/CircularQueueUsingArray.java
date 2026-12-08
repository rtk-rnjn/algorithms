final class CircularQueueUsingArray {
    private final int[] items;
    private int front;
    private int size;

    CircularQueueUsingArray(final int capacity) {
        if (capacity <= 0) {
            throw new IllegalArgumentException("capacity must be positive");
        }
        items = new int[capacity];
    }

    public void enqueue(final int value) {
        if (size == items.length) {
            throw new IllegalStateException("queue is full");
        }
        items[(front + size) % items.length] = value;
        size++;
    }

    public int dequeue() {
        if (size == 0) {
            throw new IllegalStateException("queue is empty");
        }
        final int value = items[front];
        front = (front + 1) % items.length;
        size--;
        return value;
    }

    public static void main(final String[] args) {
        final CircularQueueUsingArray queue = new CircularQueueUsingArray(3);
        queue.enqueue(1);
        queue.enqueue(2);
        System.out.println(queue.dequeue());
    }
}
