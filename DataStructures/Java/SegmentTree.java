public final class SegmentTree {
    private final int size;
    private final long[] tree;

    public SegmentTree(final int[] values) {
        size = values.length;
        tree = new long[size == 0 ? 0 : 4 * size];
        if (size > 0) {
            build(values, 1, 0, size - 1);
        }
    }

    private void build(final int[] values, final int node, final int left, final int right) {
        if (left == right) {
            tree[node] = values[left];
            return;
        }
        int middle = (left + right) / 2;
        build(values, node * 2, left, middle);
        build(values, node * 2 + 1, middle + 1, right);
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    public void update(final int index, final int value) {
        checkIndex(index);
        update(1, 0, size - 1, index, value);
    }

    private void update(final int node, final int left, final int right, final int index, final int value) {
        if (left == right) {
            tree[node] = value;
            return;
        }
        int middle = (left + right) / 2;
        if (index <= middle) {
            update(node * 2, left, middle, index, value);
        } else {
            update(node * 2 + 1, middle + 1, right, index, value);
        }
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    public long query(final int start, final int end) {
        if (start < 0 || end < start || end >= size) {
            throw new IndexOutOfBoundsException("invalid query range");
        }
        return query(1, 0, size - 1, start, end);
    }

    private long query(final int node, final int left, final int right, final int start, final int end) {
        if (start <= left && right <= end) {
            return tree[node];
        }
        int middle = (left + right) / 2;
        long result = 0;
        if (start <= middle) {
            result += query(node * 2, left, middle, start, end);
        }
        if (end > middle) {
            result += query(node * 2 + 1, middle + 1, right, start, end);
        }
        return result;
    }

    private void checkIndex(final int index) {
        if (index < 0 || index >= size) {
            throw new IndexOutOfBoundsException("index out of range");
        }
    }

    public static void main(final String[] args) {
        SegmentTree tree = new SegmentTree(new int[] {1, 2, 3, 4});
        System.out.println(tree.query(1, 3));
    }
}
