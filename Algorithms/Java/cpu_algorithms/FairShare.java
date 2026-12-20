import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public final class FairShare {
    private FairShare() { }

    private static final class Result {
        private final List<int[]> timeline;
        private final int[][] metrics;

        Result(final List<int[]> execution, final int[][] processMetrics) {
            timeline = execution;
            metrics = processMetrics;
        }
    }

    private static Result schedule(final int[][] processes) {
        int size = processes.length;
        int[] remaining = new int[size];
        int[] used = new int[size];
        int[] starts = new int[size];
        int[] completion = new int[size];
        Arrays.fill(starts, -1);
        Map<Integer, Integer> shares = new HashMap<>();
        for (int i = 0; i < size; i++) {
            if (processes[i].length < 5 || processes[i][1] < 0 || processes[i][2] <= 0 || processes[i][4] <= 0) {
                throw new IllegalArgumentException("process needs valid id, arrival, burst, user, and share");
            }
            Integer oldShare = shares.putIfAbsent(processes[i][3], processes[i][4]);
            if (oldShare != null && oldShare != processes[i][4]) {
                throw new IllegalArgumentException("processes belonging to one user must have the same share");
            }
            remaining[i] = processes[i][2];
        }
        List<int[]> timeline = new ArrayList<>();
        int time = 0;
        int finished = 0;
        while (finished < size) {
            int selected = -1;
            for (int i = 0; i < size; i++) {
                if (remaining[i] == 0 || processes[i][1] > time) {
                    continue;
                }
                if (selected < 0 || userRatio(processes, used, i, shares)
                    < userRatio(processes, used, selected, shares)) {
                    selected = i;
                }
            }
            if (selected < 0) {
                int next = Integer.MAX_VALUE;
                for (int i = 0; i < size; i++) {
                    if (remaining[i] > 0) {
                        next = Math.min(next, processes[i][1]);
                    }
                }
                timeline.add(new int[] {-1, time, next});
                time = next;
                continue;
            }
            if (starts[selected] < 0) {
                starts[selected] = time;
            }
            timeline.add(new int[] {processes[selected][0], time, time + 1});
            remaining[selected]--;
            used[selected]++;
            time++;
            if (remaining[selected] == 0) {
                completion[selected] = time;
                finished++;
            }
        }
        int[][] metrics = new int[size][6];
        for (int i = 0; i < size; i++) {
            int turnaround = completion[i] - processes[i][1];
            metrics[i] = new int[] {processes[i][0], starts[i], completion[i],
                turnaround - processes[i][2], turnaround, starts[i] - processes[i][1]};
        }
        return new Result(timeline, metrics);
    }

    private static double userRatio(
        final int[][] processes, final int[] used, final int index, final Map<Integer, Integer> shares
    ) {
        int total = 0;
        for (int i = 0; i < processes.length; i++) {
            if (processes[i][3] == processes[index][3]) {
                total += used[i];
            }
        }
        return (double) total / shares.get(processes[index][3]);
    }

    public static void main(final String[] args) {
        Result result = schedule(new int[][] {{1, 0, 5, 1, 1}, {2, 0, 5, 2, 2}});
        System.out.println(Arrays.deepToString(result.timeline.toArray()));
        System.out.println(Arrays.deepToString(result.metrics));
    }
}
