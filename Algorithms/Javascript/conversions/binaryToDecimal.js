const binaryToDecimal = (value) => {
    if (!/^[01]+$/.test(value)) throw new TypeError('value must contain only binary digits');
    return Number.parseInt(value, 2);
};

console.log(binaryToDecimal('10101'));
