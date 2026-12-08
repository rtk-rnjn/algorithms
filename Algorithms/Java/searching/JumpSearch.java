final class JumpSearch {
    public static int search(final int[] values, final int target) {
        if (values.length == 0) {
            return -1;
        }
        final int step = Math.max(1, (int) Math.sqrt(values.length));
        int start = 0;
        int end = step;
        while (start < values.length && values[Math.min(end, values.length) - 1] < target) {
            start = end;
            end += step;
        }
        for (int i = start; i < Math.min(end, values.length); i++) {
            if (values[i] == target) {
                return i;
            }
        }
        return -1;
    }

    public static void main(final String[] args) {
        System.out.println(search(new int[] {1, 3, 5, 7, 9, 11}, 7));
    }
}
