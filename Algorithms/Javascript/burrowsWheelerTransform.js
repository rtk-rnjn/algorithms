function burrowsWheelerTransform (text) {
    const characters = Array.from(text);
    const size = characters.length;
    if (size === 0) return { transformed: '', primaryIndex: 0 };

    let order = Array.from({ length: size }, (_, index) => index)
        .sort((first, second) => characters[first] < characters[second] ? -1 : characters[first] > characters[second] ? 1 : 0);
    let classes = Array(size).fill(0);
    for (let rank = 1; rank < size; rank++) {
        const previous = order[rank - 1];
        const current = order[rank];
        classes[current] = classes[previous] + Number(characters[previous] !== characters[current]);
    }

    for (let length = 1; length < size; length *= 2) {
        order = Array.from({ length: size }, (_, index) => index)
            .sort((first, second) => {
                const firstClass = classes[first] - classes[second];
                if (firstClass !== 0) return firstClass;
                return classes[(first + length) % size] - classes[(second + length) % size];
            });
        const nextClasses = Array(size).fill(0);
        for (let rank = 1; rank < size; rank++) {
            const previous = order[rank - 1];
            const current = order[rank];
            const differs = classes[previous] !== classes[current]
                || classes[(previous + length) % size] !== classes[(current + length) % size];
            nextClasses[current] = nextClasses[previous] + Number(differs);
        }
        classes = nextClasses;
    }

    return {
        transformed: order.map((index) => characters[(index + size - 1) % size]).join(''),
        primaryIndex: order.indexOf(0)
    };
}

console.log(burrowsWheelerTransform('banana'));
