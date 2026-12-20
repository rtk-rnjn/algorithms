function lyndonFactorization (text) {
    const characters = Array.from(text);
    const factors = [];
    let start = 0;
    while (start < characters.length) {
        let scan = start + 1;
        let candidate = start;
        while (scan < characters.length && characters[candidate] <= characters[scan]) {
            if (characters[candidate] < characters[scan]) candidate = start;
            else candidate++;
            scan++;
        }
        const factorLength = scan - candidate;
        while (start <= candidate) {
            factors.push(characters.slice(start, start + factorLength).join(''));
            start += factorLength;
        }
    }
    return factors;
}

console.log(lyndonFactorization('banana'));
