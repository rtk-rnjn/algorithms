import java.util.ArrayList;
import java.util.List;

public class LyndonFactorization {
    public static List<String> factorize(final String text) {
        List<String> factors = new ArrayList<>();
        int start = 0;
        while (start < text.length()) {
            int scan = start + 1;
            int candidate = start;
            while (scan < text.length() && text.charAt(candidate) <= text.charAt(scan)) {
                if (text.charAt(candidate) < text.charAt(scan)) {
                    candidate = start;
                } else {
                    candidate++;
                }
                scan++;
            }
            int factorLength = scan - candidate;
            while (start <= candidate) {
                factors.add(text.substring(start, start + factorLength));
                start += factorLength;
            }
        }
        return factors;
    }

    public static void main(final String[] args) {
        System.out.println(factorize("banana"));
    }
}
