import java.util.ArrayDeque;
import java.util.Deque;

final class InfixToPostfix {
    public static String convert(final String expression) {
        final Deque<Character> operators = new ArrayDeque<>();
        final StringBuilder output = new StringBuilder();
        for (String token : expression.split("\\s+")) {
            if (token.matches("\\d+")) {
                output.append(token).append(' ');
            } else if (token.equals("(")) {
                operators.push('(');
            } else if (token.equals(")")) {
                while (!operators.isEmpty() && operators.peek() != '(') {
                    output.append(operators.pop()).append(' ');
                }
                if (operators.isEmpty()) {
                    throw new IllegalArgumentException("unmatched closing parenthesis");
                }
                operators.pop();
            } else {
                while (!operators.isEmpty() && operators.peek() != '('
                    && precedence(operators.peek()) >= precedence(token.charAt(0))) {
                    output.append(operators.pop()).append(' ');
                }
                operators.push(token.charAt(0));
            }
        }
        while (!operators.isEmpty()) {
            final char operator = operators.pop();
            if (operator == '(') {
                throw new IllegalArgumentException("unmatched opening parenthesis");
            }
            output.append(operator).append(' ');
        }
        return output.toString().trim();
    }

    private static int precedence(final char operator) {
        return operator == '+' || operator == '-' ? 1 : 2;
    }

    public static void main(final String[] args) {
        System.out.println(convert("3 + 4 * 2"));
    }
}
