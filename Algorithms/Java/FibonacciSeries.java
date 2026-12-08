import java.util.ArrayList;
import java.util.List;

final class FibonacciSeries {
    public static List<Long> generate(final int count) {
        if (count < 0) {
            throw new IllegalArgumentException("count must not be negative");
        }
        final List<Long> values = new ArrayList<>();
        long first = 0;
        long second = 1;

        for (int i = 0; i < count; i++) {
            values.add(first);
            final long next = first + second;
            first = second;
            second = next;
        }
        return values;
    }

    public static void main(final String[] args) {
        System.out.println(generate(10));
    }
}
