const gcd = (left, right) => {
    while (right !== 0) [left, right] = [right, left % right];
    return Math.abs(left);
};

const lcm = (left, right) => (left === 0 || right === 0 ? 0 : Math.abs((left / gcd(left, right)) * right));

console.log(lcm(12, 18));
