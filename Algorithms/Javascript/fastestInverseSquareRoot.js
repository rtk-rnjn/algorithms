const fastInverseSquareRoot = (value) => {
    if (value <= 0) throw new RangeError('value must be positive');
    const buffer = new ArrayBuffer(4);
    const view = new DataView(buffer);
    const half = value * 0.5;
    view.setFloat32(0, value, true);
    const bits = view.getUint32(0, true);
    view.setUint32(0, 0x5F3759DF - (bits >>> 1), true);
    let estimate = view.getFloat32(0, true);
    estimate *= 1.5 - half * estimate * estimate;
    return estimate;
};

console.log(fastInverseSquareRoot(4));
