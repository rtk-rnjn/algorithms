const evaluatePostfix = (expression) => {
    const values = [];
    for (const token of expression.split(/\s+/)) {
        if (['+', '-', '*', '/'].includes(token)) {
            const right = values.pop();
            const left = values.pop();
            if (token === '+') values.push(left + right);
            else if (token === '-') values.push(left - right);
            else if (token === '*') values.push(left * right);
            else values.push(Math.trunc(left / right));
        } else values.push(Number(token));
    }
    if (values.length !== 1) throw new TypeError('invalid postfix expression');
    return values[0];
};

console.log(evaluatePostfix('12 3 4 * +'));
