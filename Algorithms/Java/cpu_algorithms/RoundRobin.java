import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class RoundRobin {
    private RoundRobin() { }

    private static final class Result {
        private final List<int[]> timeline;
        private final int[][] metrics;

        Result(final List<int[]> execution, final int[][] processMetrics) {
            timeline = execution;
            metrics = processMetrics;
        }
    }

    private static Result schedule(final int[][] processes, final int quantum) {
        if (quantum <= 0) {
            throw new IllegalArgumentException("quantum must be positive");
        }
        int size = processes.length;
        int[] order = new int[size];
        int[] remaining = new int[size];
        int[] starts = new int[size];
        int[] completion = new int[size];
        Arrays.fill(starts, -1);
        for (int i = 0; i < size; i++) {
            if (processes[i].length < 3 || processes[i][1] < 0 || processes[i][2] <= 0) {
                throw new IllegalArgumentException("each process needs id, non-negative arrival, and positive burst");
            }
            order[i] = i;
            remaining[i] = processes[i][2];
        }
        for (int i = 0; i < size; i++) {
            for (int j = i + 1; j < size; j++) {
                if (processes[order[j]][1] < processes[order[i]][1]) {
                    int temp = order[i];
                    order[i] = order[j];
                    order[j] = temp;
                }
            }
        }
        ArrayDeque<Integer> ready = new ArrayDeque<>();
        List<int[]> timeline = new ArrayList<>();
        int time = 0;
        int next = 0;
        int finished = 0;
        while (finished < size) {
            if (ready.isEmpty() && next < size && time < processes[order[next]][1]) {
                timeline.add(new int[] {-1, time, processes[order[next]][1]});
                time = processes[order[next]][1];
            }
            while (next < size && processes[order[next]][1] <= time) {
                ready.addLast(order[next++]);
            }
            int index = ready.removeFirst();
            if (starts[index] < 0) {
                starts[index] = time;
            }
            int duration = Math.min(quantum, remaining[index]);
            timeline.add(new int[] {processes[index][0], time, time + duration});
            time += duration;
            remaining[index] -= duration;
            while (next < size && processes[order[next]][1] <= time) {
                ready.addLast(order[next++]);
            }
            if (remaining[index] > 0) {
                ready.addLast(index);
            } else {
                completion[index] = time;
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

    public static void main(final String[] args) {
        Result result = schedule(new int[][] {{1, 0, 5}, {2, 1, 3}, {3, 2, 1}}, 2);
        System.out.println(Arrays.deepToString(result.timeline.toArray()));
        System.out.println(Arrays.deepToString(result.metrics));
    }
}
