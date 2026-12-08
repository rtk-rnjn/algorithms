const stringToInt = (value) => {
    if (!/^[+-]?\d+$/.test(value)) throw new TypeError('value must be an integer string');
    return Number.parseInt(value, 10);
};

console.log(stringToInt('2026'));
