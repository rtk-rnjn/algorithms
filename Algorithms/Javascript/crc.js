const crc32 = (data) => {
    let crc = 0xFFFFFFFF;
    for (const character of data) {
        crc ^= character.charCodeAt(0);
        for (let bit = 0; bit < 8; bit++) crc = (crc >>> 1) ^ ((crc & 1) ? 0xEDB88320 : 0);
    }
    return (~crc) >>> 0;
};

console.log(crc32('123456789').toString(16).padStart(8, '0'));
