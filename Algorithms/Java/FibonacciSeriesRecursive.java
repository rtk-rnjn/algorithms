import java.util.ArrayList;
import java.util.List;

final class FibonacciSeriesRecursive {
    public static List<Long> generate(final int count) {
        if (count < 0) {
            throw new IllegalArgumentException("count must not be negative");
        }
        final List<Long> values = new ArrayList<>();
        fill(values, count, 0, 0, 1);
        return values;
    }

    private static void fill(
        final List<Long> values,
        final int count,
        final int index,
        final long first,
        final long second
    ) {
        if (index == count) {
            return;
        }
        values.add(first);
        fill(values, count, index + 1, second, first + second);
    }

    public static void main(final String[] args) {
        System.out.println(generate(10));
    }
}
