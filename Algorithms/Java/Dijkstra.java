import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.PriorityQueue;

public class Dijkstra {
    private static final long INFINITY = Long.MAX_VALUE / 4;

    private static class Edge {
        private final int to;
        private final int weight;

        Edge(final int destination, final int edgeWeight) {
            to = destination;
            weight = edgeWeight;
        }
    }

    private static class State implements Comparable<State> {
        private final int vertex;
        private final long distance;

        State(final int currentVertex, final long currentDistance) {
            vertex = currentVertex;
            distance = currentDistance;
        }

        @Override
        public int compareTo(final State other) {
            return Long.compare(distance, other.distance);
        }
    }

    public static long[] dijkstra(final int vertices, final int[][] edges, final int source) {
        if (vertices <= 0 || source < 0 || source >= vertices) {
            throw new IllegalArgumentException("invalid vertex count or source");
        }
        List<List<Edge>> adjacency = new ArrayList<>(vertices);
        for (int i = 0; i < vertices; i++) {
            adjacency.add(new ArrayList<>());
        }
        for (int[] edge : edges) {
            if (edge[0] < 0 || edge[0] >= vertices || edge[1] < 0 || edge[1] >= vertices) {
                throw new IndexOutOfBoundsException("edge endpoint out of range");
            }
            if (edge[2] < 0) {
                throw new IllegalArgumentException("Dijkstra requires non-negative edge weights");
            }
            adjacency.get(edge[0]).add(new Edge(edge[1], edge[2]));
        }

        long[] distances = new long[vertices];
        Arrays.fill(distances, INFINITY);
        distances[source] = 0;
        PriorityQueue<State> queue = new PriorityQueue<>();
        queue.add(new State(source, 0));
        while (!queue.isEmpty()) {
            State state = queue.remove();
            if (state.distance != distances[state.vertex]) {
                continue;
            }
            for (Edge edge : adjacency.get(state.vertex)) {
                long candidate = state.distance + edge.weight;
                if (candidate < distances[edge.to]) {
                    distances[edge.to] = candidate;
                    queue.add(new State(edge.to, candidate));
                }
            }
        }
        return distances;
    }

    public static void main(final String[] args) {
        System.out.println(Arrays.toString(dijkstra(
            5, new int[][] {{0, 1, 4}, {0, 2, 1}, {2, 1, 2}, {1, 3, 1}}, 0)));
    }
}
