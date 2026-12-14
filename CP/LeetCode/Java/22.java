// 22. Generate Parentheses

import java.util.ArrayList;
import java.util.List;

final class Solution {
    public List<String> generateParenthesis(final int n) {
        final List<String> result = new ArrayList<>();
        build(result, new StringBuilder(), 0, 0, n);
        return result;
    }

    private void build(final List<String> result, final StringBuilder current,
                       final int left, final int right, final int n) {
        if (current.length() == 2 * n) {
            result.add(current.toString());
            return;
        }
        if (left < n) {
            current.append('(');
            build(result, current, left + 1, right, n);
            current.deleteCharAt(current.length() - 1);
        }
        if (right < left) {
            current.append(')');
            build(result, current, left, right + 1, n);
            current.deleteCharAt(current.length() - 1);
        }
    }
}
