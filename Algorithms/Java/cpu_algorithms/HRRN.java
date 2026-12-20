import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class HRRN {
    private HRRN() { }

    private static final class Result {
        private final List<int[]> timeline;
        private final int[][] metrics;

        Result(final List<int[]> execution, final int[][] processMetrics) {
            timeline = execution;
            metrics = processMetrics;
        }
    }

    private static Result schedule(final int[][] input) {
        int size = input.length;
        int[][] processes = new int[size][3];
        boolean[] complete = new boolean[size];
        int[] firstStart = new int[size];
        int[] completion = new int[size];
        Arrays.fill(firstStart, -1);
        for (int i = 0; i < size; i++) {
            if (input[i].length < 3 || input[i][1] < 0 || input[i][2] <= 0) {
                throw new IllegalArgumentException("each process needs id, non-negative arrival, and positive burst");
            }
            processes[i] = Arrays.copyOf(input[i], 3);
        }
        List<int[]> timeline = new ArrayList<>();
        int time = 0;
        int finished = 0;
        while (finished < size) {
            int selected = -1;
            double bestRatio = -1;
            for (int i = 0; i < size; i++) {
                if (!complete[i] && processes[i][1] <= time) {
                    double ratio = (double) (time - processes[i][1] + processes[i][2]) / processes[i][2];
                    if (ratio > bestRatio) {
                        selected = i;
                        bestRatio = ratio;
                    }
                }
            }
            if (selected < 0) {
                int next = Integer.MAX_VALUE;
                for (int i = 0; i < size; i++) {
                    if (!complete[i]) {
                        next = Math.min(next, processes[i][1]);
                    }
                }
                timeline.add(new int[] {-1, time, next});
                time = next;
                continue;
            }
            int[] process = processes[selected];
            firstStart[selected] = time;
            int end = time + process[2];
            timeline.add(new int[] {process[0], time, end});
            time = end;
            completion[selected] = time;
            complete[selected] = true;
            finished++;
        }
        int[][] metrics = new int[size][6];
        for (int i = 0; i < size; i++) {
            int turnaround = completion[i] - processes[i][1];
            metrics[i] = new int[] {processes[i][0], firstStart[i], completion[i],
                turnaround - processes[i][2], turnaround, firstStart[i] - processes[i][1]};
        }
        return new Result(timeline, metrics);
    }

    public static void main(final String[] args) {
        Result result = schedule(new int[][] {{1, 0, 7}, {2, 2, 4}, {3, 4, 1}});
        System.out.println(Arrays.deepToString(result.timeline.toArray()));
        System.out.println(Arrays.deepToString(result.metrics));
    }
}
