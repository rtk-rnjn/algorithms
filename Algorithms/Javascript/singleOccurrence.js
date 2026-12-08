const singleOccurrence = (values) => values.reduce((result, value) => result ^ value, 0);

console.log(singleOccurrence([1, 2, 3, 2, 1]));
