# Fake ITCH 5.0 file for testing. Framing and lengths are real, bodies are zeros.
# usage: python3 tools/make_sample.py data/sample.itch 1000000
import random
import struct
import sys

LENGTHS = {b"S": 12, b"R": 39, b"A": 36, b"F": 40, b"E": 31,
           b"C": 36, b"X": 23, b"D": 19, b"U": 35, b"P": 44}
# roughly the real mix, adds/deletes dominate
WEIGHTS = {b"S": 0.0001, b"R": 0.001, b"A": 0.40, b"F": 0.01, b"E": 0.03,
           b"C": 0.002, b"X": 0.02, b"D": 0.38, b"U": 0.15, b"P": 0.007}


def main():
    path, n = sys.argv[1], int(sys.argv[2])
    types = random.choices(list(WEIGHTS), weights=list(WEIGHTS.values()), k=n)
    with open(path, "wb") as f:
        for t in types:
            length = LENGTHS[t]
            f.write(struct.pack(">H", length))
            f.write(t + bytes(length - 1))
    print(f"wrote {n} messages to {path}")


if __name__ == "__main__":
    main()
