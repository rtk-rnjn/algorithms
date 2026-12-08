const infixToPostfix = (expression) => {
    const precedence = { '+': 1, '-': 1, '*': 2, '/': 2 };
    const operators = [];
    const output = [];
    for (const token of expression.match(/\d+|[()+*\/-]/g) ?? []) {
        if (Object.hasOwn(precedence, token)) {
            while (operators.length > 0 && operators.at(-1) !== '(' && precedence[operators.at(-1)] >= precedence[token]) {
                output.push(operators.pop());
            }
            operators.push(token);
        } else if (token === '(') operators.push(token);
        else if (token === ')') {
            while (operators.length > 0 && operators.at(-1) !== '(') output.push(operators.pop());
            if (operators.pop() !== '(') throw new TypeError('unmatched closing parenthesis');
        } else output.push(token);
    }
    while (operators.length > 0) {
        const operator = operators.pop();
        if (operator === '(') throw new TypeError('unmatched opening parenthesis');
        output.push(operator);
    }
    return output.join(' ');
};

console.log(infixToPostfix('3 + 4 * 2'));
