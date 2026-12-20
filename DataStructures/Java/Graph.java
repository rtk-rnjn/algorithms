import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.List;

public final class Graph {
    public static final class Edge {
        private final int vertex;
        private final int weight;

        Edge(final int destination, final int edgeWeight) {
            vertex = destination;
            weight = edgeWeight;
        }

        public int getVertex() {
            return vertex;
        }

        public int getWeight() {
            return weight;
        }
    }

    private final List<List<Edge>> adjacency;
    private final boolean directed;

    public Graph(final int vertices, final boolean isDirected) {
        if (vertices < 0) {
            throw new IllegalArgumentException("vertices must be non-negative");
        }
        adjacency = new ArrayList<>(vertices);
        for (int i = 0; i < vertices; i++) {
            adjacency.add(new ArrayList<>());
        }
        directed = isDirected;
    }

    public void addEdge(final int source, final int destination, final int weight) {
        checkVertex(source);
        checkVertex(destination);
        adjacency.get(source).add(new Edge(destination, weight));
        if (!directed) {
            adjacency.get(destination).add(new Edge(source, weight));
        }
    }

    public List<Edge> neighbors(final int vertex) {
        checkVertex(vertex);
        return new ArrayList<>(adjacency.get(vertex));
    }

    public List<Integer> breadthFirstSearch(final int start) {
        checkVertex(start);
        boolean[] visited = new boolean[adjacency.size()];
        List<Integer> order = new ArrayList<>();
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        visited[start] = true;
        queue.add(start);
        while (!queue.isEmpty()) {
            int vertex = queue.remove();
            order.add(vertex);
            for (Edge edge : adjacency.get(vertex)) {
                if (!visited[edge.getVertex()]) {
                    visited[edge.getVertex()] = true;
                    queue.add(edge.getVertex());
                }
            }
        }
        return order;
    }

    private void checkVertex(final int vertex) {
        if (vertex < 0 || vertex >= adjacency.size()) {
            throw new IndexOutOfBoundsException("vertex out of range");
        }
    }

    public static void main(final String[] args) {
        Graph graph = new Graph(3, false);
        graph.addEdge(0, 1, 4);
        System.out.println(graph.breadthFirstSearch(0));
    }
}
