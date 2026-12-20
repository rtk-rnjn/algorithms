public class FloydWarshall {
    public static boolean floydWarshall(final long[][] distances) {
        int size = distances.length;
        for (long[] row : distances) {
            if (row.length != size) {
                throw new IllegalArgumentException("distance matrix must be square");
            }
        }
        final long infinity = Long.MAX_VALUE / 4;
        for (int middle = 0; middle < size; middle++) {
            for (int start = 0; start < size; start++) {
                if (distances[start][middle] == infinity) {
                    continue;
                }
                for (int end = 0; end < size; end++) {
                    if (distances[middle][end] == infinity) {
                        continue;
                    }
                    long candidate = distances[start][middle] + distances[middle][end];
                    if (candidate < distances[start][end]) {
                        distances[start][end] = candidate;
                    }
                }
            }
        }
        for (int vertex = 0; vertex < size; vertex++) {
            if (distances[vertex][vertex] < 0) {
                return false;
            }
        }
        return true;
    }

    public static void main(final String[] args) {
        final long infinity = Long.MAX_VALUE / 4;
        long[][] distances = {{0, 3, infinity}, {infinity, 0, 2}, {1, infinity, 0}};
        floydWarshall(distances);
        for (long[] row : distances) {
            for (long distance : row) {
                System.out.print((distance == infinity ? "INF" : distance) + " ");
            }
            System.out.println();
        }
    }
}
