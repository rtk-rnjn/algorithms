const isArmstrong = (value) => {
    if (value < 0) return false;
    const digits = String(value).split('').map(Number);
    const power = digits.length;
    return digits.reduce((sum, digit) => sum + digit ** power, 0) === value;
};

console.log(isArmstrong(153));
