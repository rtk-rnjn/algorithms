import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

final class DuplicateNumbers {
    public static List<Integer> find(final int[] values) {
        final Set<Integer> seen = new HashSet<>();
        final Set<Integer> added = new HashSet<>();
        final List<Integer> duplicates = new ArrayList<>();
        for (int value : values) {
            if (!seen.add(value) && added.add(value)) {
                duplicates.add(value);
            }
        }
        return duplicates;
    }

    public static void main(final String[] args) {
        System.out.println(find(new int[] {1, 2, 3, 2, 4, 1}));
    }
}
