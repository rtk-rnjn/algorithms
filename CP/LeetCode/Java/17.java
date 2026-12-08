import java.util.ArrayList;
import java.util.List;

final class Solution {
    private static final String[] LETTERS = {
        "", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"
    };

    public List<String> letterCombinations(final String digits) {
        final List<String> result = new ArrayList<>();
        if (!digits.isEmpty()) {
            buildCombinations(digits, 0, new StringBuilder(), result);
        }
        return result;
    }

    private void buildCombinations(
        final String digits,
        final int index,
        final StringBuilder current,
        final List<String> result
    ) {
        if (index == digits.length()) {
            result.add(current.toString());
            return;
        }
        final String letters = LETTERS[digits.charAt(index) - '0'];
        for (int i = 0; i < letters.length(); i++) {
            current.append(letters.charAt(i));
            buildCombinations(digits, index + 1, current, result);
            current.deleteCharAt(current.length() - 1);
        }
    }
}
