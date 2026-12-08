const moveByDPosition = (values, distance) => {
    if (values.length === 0) return values;
    const shift = ((distance % values.length) + values.length) % values.length;
    return values.slice(shift).concat(values.slice(0, shift));
};

console.log(moveByDPosition([1, 2, 3, 4, 5], 2));
