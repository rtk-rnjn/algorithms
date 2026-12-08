const gcd = (left, right) => {
    while (right !== 0) [left, right] = [right, left % right];
    return Math.abs(left);
};

console.log(gcd(10, 15));
