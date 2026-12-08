final class InterpolationSearch {
    public static int search(final int[] values, final int target) {
        int low = 0;
        int high = values.length - 1;
        while (low <= high && target >= values[low] && target <= values[high]) {
            if (values[low] == values[high]) {
                return values[low] == target ? low : -1;
            }
            final long numerator = (long) (target - values[low]) * (high - low);
            final int position = low + (int) (numerator / (values[high] - values[low]));
            if (values[position] == target) {
                return position;
            }
            if (values[position] < target) {
                low = position + 1;
            } else {
                high = position - 1;
            }
        }
        return -1;
    }

    public static void main(final String[] args) {
        System.out.println(search(new int[] {10, 20, 30, 40, 50}, 40));
    }
}
