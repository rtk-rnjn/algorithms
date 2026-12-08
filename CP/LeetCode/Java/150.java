import java.util.ArrayDeque;
import java.util.Deque;

final class Solution {
    public int evalRPN(final String[] tokens) {
        final Deque<Integer> values = new ArrayDeque<>();
        for (String token : tokens) {
            if (token.length() == 1 && "+-*/".contains(token)) {
                final int right = values.pop();
                final int left = values.pop();
                switch (token) {
                    case "+": values.push(left + right); break;
                    case "-": values.push(left - right); break;
                    case "*": values.push(left * right); break;
                    default: values.push(left / right);
                }
            } else {
                values.push(Integer.parseInt(token));
            }
        }
        return values.pop();
    }
}
