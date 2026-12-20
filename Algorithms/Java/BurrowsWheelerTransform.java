import java.util.Arrays;
import java.util.Comparator;

public class BurrowsWheelerTransform {
    public static final class Result {
        private final String transformed;
        private final int primaryIndex;

        Result(final String value, final int index) {
            transformed = value;
            primaryIndex = index;
        }

        public String getTransformed() {
            return transformed;
        }

        public int getPrimaryIndex() {
            return primaryIndex;
        }
    }

    public static Result transform(final String text) {
        int size = text.length();
        if (size == 0) {
            return new Result("", 0);
        }
        Integer[] order = new Integer[size];
        for (int i = 0; i < size; i++) {
            order[i] = i;
        }
        Arrays.sort(order, Comparator.comparingInt(text::charAt));
        int[] classes = new int[size];
        for (int rank = 1; rank < size; rank++) {
            int previous = order[rank - 1];
            int current = order[rank];
            classes[current] = classes[previous] + (text.charAt(previous) == text.charAt(current) ? 0 : 1);
        }
        for (int length = 1; length < size; length *= 2) {
            final int step = length;
            final int[] currentClasses = classes;
            Arrays.sort(order, (first, second) -> {
                int firstClass = Integer.compare(currentClasses[first], currentClasses[second]);
                if (firstClass != 0) {
                    return firstClass;
                }
                return Integer.compare(
                    currentClasses[(first + step) % size],
                    currentClasses[(second + step) % size]
                );
            });
            int[] nextClasses = new int[size];
            for (int rank = 1; rank < size; rank++) {
                int previous = order[rank - 1];
                int current = order[rank];
                boolean differs = classes[previous] != classes[current]
                    || classes[(previous + length) % size] != classes[(current + length) % size];
                nextClasses[current] = nextClasses[previous] + (differs ? 1 : 0);
            }
            classes = nextClasses;
        }

        StringBuilder transformed = new StringBuilder(size);
        int primaryIndex = -1;
        for (int rank = 0; rank < size; rank++) {
            int start = order[rank];
            if (start == 0) {
                primaryIndex = rank;
            }
            transformed.append(text.charAt((start + size - 1) % size));
        }
        return new Result(transformed.toString(), primaryIndex);
    }

    public static void main(final String[] args) {
        Result result = transform("banana");
        System.out.println(result.getTransformed() + " " + result.getPrimaryIndex());
    }
}
