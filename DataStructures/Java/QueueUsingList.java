import java.util.ArrayList;

final class QueueUsingList {
    private final ArrayList<Integer> items = new ArrayList<>();
    private int front;

    public void enqueue(final int value) {
        items.add(value);
    }

    public int dequeue() {
        if (front == items.size()) {
            throw new IllegalStateException("queue is empty");
        }
        final int value = items.get(front++);
        if (front > 32 && front * 2 >= items.size()) {
            items.subList(0, front).clear();
            front = 0;
        }
        return value;
    }

    public static void main(final String[] args) {
        final QueueUsingList queue = new QueueUsingList();
        queue.enqueue(1);
        System.out.println(queue.dequeue());
    }
}
