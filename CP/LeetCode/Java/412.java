import java.util.ArrayList;
import java.util.List;

final class Solution {
    public List<String> fizzBuzz(final int limit) {
        final List<String> result = new ArrayList<>();
        for (int value = 1; value <= limit; value++) {
            if (value % 15 == 0) {
                result.add("FizzBuzz");
            } else if (value % 3 == 0) {
                result.add("Fizz");
            } else if (value % 5 == 0) {
                result.add("Buzz");
            } else {
                result.add(String.valueOf(value));
            }
        }
        return result;
    }
}
