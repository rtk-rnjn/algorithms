final class ExponentialSearch {
    public static int search(final int[] values, final int target) {
        if (values.length == 0) {
            return -1;
        }
        if (values[0] == target) {
            return 0;
        }
        int bound = 1;
        while (bound < values.length && values[bound] < target) {
            bound *= 2;
        }
        int left = bound / 2;
        int right = Math.min(bound, values.length - 1);
        while (left <= right) {
            final int middle = left + (right - left) / 2;
            if (values[middle] == target) {
                return middle;
            }
            if (values[middle] < target) {
                left = middle + 1;
            } else {
                right = middle - 1;
            }
        }
        return -1;
    }

    public static void main(final String[] args) {
        System.out.println(search(new int[] {2, 3, 4, 10, 40}, 10));
    }
}
