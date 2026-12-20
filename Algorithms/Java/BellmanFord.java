import java.util.Arrays;

public class BellmanFord {
    private static final long INFINITY = Long.MAX_VALUE / 4;

    public static boolean bellmanFord(
        final int vertices, final int[][] edges, final int source, final long[] distances
    ) {
        if (vertices <= 0 || source < 0 || source >= vertices || distances.length != vertices) {
            throw new IllegalArgumentException("invalid vertex count, source, or distance array");
        }
        for (int[] edge : edges) {
            if (edge[0] < 0 || edge[0] >= vertices || edge[1] < 0 || edge[1] >= vertices) {
                throw new IndexOutOfBoundsException("edge endpoint out of range");
            }
        }

        Arrays.fill(distances, INFINITY);
        distances[source] = 0;
        for (int pass = 0; pass < vertices - 1; pass++) {
            boolean changed = false;
            for (int[] edge : edges) {
                if (distances[edge[0]] != INFINITY
                    && distances[edge[0]] + edge[2] < distances[edge[1]]) {
                    distances[edge[1]] = distances[edge[0]] + edge[2];
                    changed = true;
                }
            }
            if (!changed) {
                break;
            }
        }
        for (int[] edge : edges) {
            if (distances[edge[0]] != INFINITY
                && distances[edge[0]] + edge[2] < distances[edge[1]]) {
                return false;
            }
        }
        return true;
    }

    public static void main(final String[] args) {
        int[][] edges = {{0, 1, 4}, {0, 2, 5}, {1, 2, -2}, {2, 3, 3}};
        long[] distances = new long[4];
        System.out.println(bellmanFord(4, edges, 0, distances) + ": " + Arrays.toString(distances));
    }
}
