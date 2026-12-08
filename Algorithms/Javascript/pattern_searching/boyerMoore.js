const boyerMoore = (text, pattern) => {
    if (pattern.length === 0) return 0;
    const lastOccurrence = new Map();
    for (let i = 0; i < pattern.length; i++) lastOccurrence.set(pattern[i], i);
    let start = 0;
    while (start + pattern.length <= text.length) {
        let index = pattern.length - 1;
        while (index >= 0 && pattern[index] === text[start + index]) index--;
        if (index < 0) return start;
        const previous = lastOccurrence.get(text[start + index]) ?? -1;
        start += Math.max(1, index - previous);
    }
    return -1;
};

console.log(boyerMoore('HERE IS A SIMPLE EXAMPLE', 'EXAMPLE'));
