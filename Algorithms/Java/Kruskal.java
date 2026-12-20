import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;

public class Kruskal {
    private static class Edge {
        private final int from;
        private final int to;
        private final int weight;

        Edge(final int start, final int end, final int edgeWeight) {
            from = start;
            to = end;
            weight = edgeWeight;
        }
    }

    private static class DisjointSet {
        private final int[] parent;
        private final int[] rank;

        DisjointSet(final int size) {
            parent = new int[size];
            rank = new int[size];
            for (int i = 0; i < size; i++) {
                parent[i] = i;
            }
        }

        int find(final int item) {
            if (parent[item] != item) {
                parent[item] = find(parent[item]);
            }
            return parent[item];
        }

        boolean union(final int first, final int second) {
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
            return true;
        }
    }

    private static List<Edge> kruskal(final int vertices, final List<Edge> edges) {
        if (vertices < 0) {
            throw new IllegalArgumentException("vertices must be non-negative");
        }
        for (Edge edge : edges) {
            if (edge.from < 0 || edge.from >= vertices || edge.to < 0 || edge.to >= vertices) {
                throw new IndexOutOfBoundsException("edge endpoint out of range");
            }
        }
        List<Edge> sorted = new ArrayList<>(edges);
        sorted.sort(Comparator.comparingInt(edge -> edge.weight));
        DisjointSet sets = new DisjointSet(vertices);
        List<Edge> selected = new ArrayList<>();
        for (Edge edge : sorted) {
            if (sets.union(edge.from, edge.to)) {
                selected.add(edge);
                if (selected.size() == vertices - 1) {
                    break;
                }
            }
        }
        return selected;
    }

    public static void main(final String[] args) {
        List<Edge> edges = Arrays.asList(
            new Edge(0, 1, 4), new Edge(0, 2, 1), new Edge(1, 2, 2),
            new Edge(1, 3, 5), new Edge(2, 3, 3)
        );
        int total = 0;
        for (Edge edge : kruskal(4, edges)) {
            total += edge.weight;
        }
        System.out.println(total);
    }
}
