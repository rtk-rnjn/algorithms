import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class MLFQ {
    private MLFQ() { }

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
        int[] quanta = {2, 4, 8};
        int[] remaining = new int[size];
        int[] level = new int[size];
        int[] used = new int[size];
        int[] readySince = new int[size];
        int[] starts = new int[size];
        int[] completion = new int[size];
        Arrays.fill(starts, -1);
        for (int i = 0; i < size; i++) {
            if (processes[i].length < 3 || processes[i][1] < 0 || processes[i][2] <= 0) {
                throw new IllegalArgumentException("each process needs id, non-negative arrival, and positive burst");
            }
            remaining[i] = processes[i][2];
            readySince[i] = processes[i][1];
        }
        List<int[]> timeline = new ArrayList<>();
        int time = 0;
        int finished = 0;
        while (finished < size) {
            if (time > 0 && time % 20 == 0) {
                for (int i = 0; i < size; i++) {
                    if (remaining[i] > 0) {
                        level[i] = 0;
                        used[i] = 0;
                    }
                }
            }
            int selected = -1;
            for (int i = 0; i < size; i++) {
                if (remaining[i] == 0 || processes[i][1] > time) {
                    continue;
                }
                if (selected < 0 || level[i] < level[selected]
                    || (level[i] == level[selected] && readySince[i] < readySince[selected])) {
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
            readySince[selected] = time;
            if (remaining[selected] == 0) {
                completion[selected] = time;
                finished++;
            } else if (used[selected] == quanta[level[selected]]) {
                if (level[selected] < quanta.length - 1) {
                    level[selected]++;
                }
                used[selected] = 0;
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

    public static void main(final String[] args) {
        Result result = schedule(new int[][] {{1, 0, 12}, {2, 1, 5}, {3, 2, 3}});
        System.out.println(Arrays.deepToString(result.timeline.toArray()));
        System.out.println(Arrays.deepToString(result.metrics));
    }
}
