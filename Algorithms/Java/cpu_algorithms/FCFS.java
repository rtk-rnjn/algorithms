import java.util.Arrays;

final class FCFS {
    public static int[][] schedule(final int[][] jobs) {
        final int[][] ordered = new int[jobs.length][];
        for (int i = 0; i < jobs.length; i++) {
            ordered[i] = jobs[i].clone();
        }
        Arrays.sort(ordered, (left, right) -> Integer.compare(left[1], right[1]));
        int currentTime = 0;
        for (int[] job : ordered) {
            final int arrival = job[1];
            final int burst = job[2];
            final int start = Math.max(currentTime, arrival);
            final int end = start + burst;
            job[1] = start;
            job[2] = end;
            job[3] = start - arrival;
            job[4] = end - arrival;
            currentTime = end;
        }
        return ordered;
    }

    public static void main(final String[] args) {
        final int[][] jobs = {{1, 0, 4, 0, 0}, {2, 1, 3, 0, 0}};
        System.out.println(Arrays.deepToString(schedule(jobs)));
    }
}
