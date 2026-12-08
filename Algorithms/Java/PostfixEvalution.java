import java.util.ArrayDeque;
import java.util.Deque;

final class PostfixEvalution {
    public static int evaluate(final String expression) {
        final Deque<Integer> values = new ArrayDeque<>();
        for (String token : expression.split("\\s+")) {
            if ("+-*/".contains(token) && token.length() == 1) {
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

    public static void main(final String[] args) {
        System.out.println(evaluate("12 3 4 * +"));
    }
}
