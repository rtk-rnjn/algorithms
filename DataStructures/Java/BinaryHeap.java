import java.util.ArrayList;
import java.util.List;
import java.util.NoSuchElementException;

public final class BinaryHeap {
    private final List<Integer> items = new ArrayList<>();
    private final boolean minimum;

    public BinaryHeap() {
        this(true);
    }

    public BinaryHeap(final boolean isMinimum) {
        minimum = isMinimum;
    }

    private boolean before(final int first, final int second) {
        return minimum ? first < second : first > second;
    }

    public void push(final int value) {
        items.add(value);
        int child = items.size() - 1;
        while (child > 0) {
            int parent = (child - 1) / 2;
            if (!before(items.get(child), items.get(parent))) {
                break;
            }
            swap(child, parent);
            child = parent;
        }
    }

    public int peek() {
        if (items.isEmpty()) {
            throw new NoSuchElementException("heap is empty");
        }
        return items.get(0);
    }

    public int pop() {
        if (items.isEmpty()) {
            throw new NoSuchElementException("heap is empty");
        }
        int root = items.get(0);
        int last = items.remove(items.size() - 1);
        if (!items.isEmpty()) {
            items.set(0, last);
            int parent = 0;
            while (2 * parent + 1 < items.size()) {
                int child = 2 * parent + 1;
                int right = child + 1;
                if (right < items.size() && before(items.get(right), items.get(child))) {
                    child = right;
                }
                if (!before(items.get(child), items.get(parent))) {
                    break;
                }
                swap(parent, child);
                parent = child;
            }
        }
        return root;
    }

    public int size() {
        return items.size();
    }

    private void swap(final int first, final int second) {
        int value = items.get(first);
        items.set(first, items.get(second));
        items.set(second, value);
    }

    public static void main(final String[] args) {
        BinaryHeap heap = new BinaryHeap();
        for (int value : new int[] {5, 2, 8, 1}) {
            heap.push(value);
        }
        while (heap.size() > 0) {
            System.out.print(heap.pop() + " ");
        }
        System.out.println();
    }
}
