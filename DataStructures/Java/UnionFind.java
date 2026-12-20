public final class UnionFind {
    private final int[] parent;
    private final int[] rank;
    private int components;

    public UnionFind(final int size) {
        if (size < 0) {
            throw new IllegalArgumentException("size must be non-negative");
        }
        parent = new int[size];
        rank = new int[size];
        components = size;
        for (int i = 0; i < size; i++) {
            parent[i] = i;
        }
    }

    public int find(final int item) {
        check(item);
        if (parent[item] != item) {
            parent[item] = find(parent[item]);
        }
        return parent[item];
    }

    public boolean union(final int first, final int second) {
        int rootA = find(first);
        int rootB = find(second);
        if (rootA == rootB) {
            return false;
        }
        if (rank[rootA] < rank[rootB]) {
            int temp = rootA;
            rootA = rootB;
            rootB = temp;
        }
        parent[rootB] = rootA;
        if (rank[rootA] == rank[rootB]) {
            rank[rootA]++;
        }
        components--;
        return true;
    }

    public boolean connected(final int first, final int second) {
        return find(first) == find(second);
    }

    public int components() {
        return components;
    }

    private void check(final int item) {
        if (item < 0 || item >= parent.length) {
            throw new IndexOutOfBoundsException("item out of range");
        }
    }

    public static void main(final String[] args) {
        UnionFind groups = new UnionFind(5);
        groups.union(0, 1);
        System.out.println(groups.connected(0, 1) + " " + groups.components());
    }
}
