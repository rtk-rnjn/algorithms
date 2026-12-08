const printHeadRecursive = (values, index = 0) => {
    if (index === values.length) return;
    console.log(values[index]);
    printHeadRecursive(values, index + 1);
};

printHeadRecursive([4, 5, 6, 7, 8, 9]);
