from __future__ import annotations

import struct


def fast_inverse_square_root(value: float) -> float:
    if value <= 0:
        message = "value must be positive"
        raise ValueError(message)
    half = value * 0.5
    bits = struct.unpack("<I", struct.pack("<f", value))[0]
    estimate = struct.unpack("<f", struct.pack("<I", 0x5F3759DF - (bits >> 1)))[0]
    return estimate * (1.5 - half * estimate * estimate)


if __name__ == "__main__":
    print(fast_inverse_square_root(4.0))
