public final class FenwickTree {
    private final int size;
    private final long[] tree;

    public FenwickTree(final int initialSize) {
        if (initialSize < 0) {
            throw new IllegalArgumentException("size must be non-negative");
        }
        size = initialSize;
        tree = new long[initialSize + 1];
    }

    public FenwickTree(final int[] values) {
        this(values.length);
        for (int i = 0; i < values.length; i++) {
            addUnchecked(i, values[i]);
        }
    }

    public void add(final int index, final long delta) {
        checkIndex(index);
        addUnchecked(index, delta);
    }

    private void addUnchecked(final int index, final long delta) {
        for (int i = index + 1; i <= size; i += i & -i) {
            tree[i] += delta;
        }
    }

    public long prefixSum(final int end) {
        if (end < 0 || end >= size) {
            throw new IndexOutOfBoundsException("index out of range");
        }
        long total = 0;
        for (int i = end + 1; i > 0; i -= i & -i) {
            total += tree[i];
        }
        return total;
    }

    public long rangeSum(final int start, final int end) {
        if (start < 0 || end < start || end >= size) {
            throw new IndexOutOfBoundsException("invalid query range");
        }
        return prefixSum(end) - (start == 0 ? 0 : prefixSum(start - 1));
    }

    private void checkIndex(final int index) {
        if (index < 0 || index >= size) {
            throw new IndexOutOfBoundsException("index out of range");
        }
    }

    public static void main(final String[] args) {
        FenwickTree tree = new FenwickTree(new int[] {1, 2, 3, 4});
        System.out.println(tree.rangeSum(1, 3));
    }
}
