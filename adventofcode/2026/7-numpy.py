import numpy as np

INPUT_FILENAME = "7.in"
IS_PART_TWO = True
TARGET = "X" if IS_PART_TWO else "SHOVEL"


def num(text: str) -> complex:
    # "+17,-161" -> 17-161j  (a point x,y stored as one complex number x + yj)
    x, y = text.split(",")
    return complex(float(x), float(y))


with open(INPUT_FILENAME) as f:
    lines = [line.split() for line in f]

names = sorted({w for w in sum(lines, []) if w.isupper()})
idx = {name: i for i, name in enumerate(names)}
A = np.zeros((len(lines), len(names)), dtype=complex)  # one row per line
b = np.zeros(len(lines), dtype=complex)

for row, w in enumerate(lines):
    A[row, idx[w[0]]] = 1
    if w[2] == "at":         # A is at x,y            ->  A = x,y
        b[row] = num(w[3])
    elif w[2] == "between":  # D is between E and B   ->  D - E/2 - B/2 = 0
        A[row, idx[w[3]]] -= 0.5
        A[row, idx[w[5]]] -= 0.5
    else:                    # B is dx,dy from A      ->  B - A = dx,dy
        A[row, idx[w[4]]] -= 1
        b[row] = num(w[2])

z = np.linalg.lstsq(A, b)[0][idx[TARGET]]
print(f"{z.real:.10g},{z.imag:.10g}")
