from __future__ import annotations


def evaluate_postfix(expression: str) -> int:
    stack = []
    for token in expression.split():
        if token in {"+", "-", "*", "/"}:
            if len(stack) < 2:
                message = "expression has too few operands"
                raise ValueError(message)
            right = stack.pop()
            left = stack.pop()
            if token == "+":
                stack.append(left + right)
            elif token == "-":
                stack.append(left - right)
            elif token == "*":
                stack.append(left * right)
            else:
                stack.append(int(left / right))
        else:
            stack.append(int(token))
    if len(stack) != 1:
        message = "expression is invalid"
        raise ValueError(message)
    return stack[0]


if __name__ == "__main__":
    print(evaluate_postfix("12 3 4 * +"))
