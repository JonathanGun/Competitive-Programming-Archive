from typing import List
import logging

LOG_LEVEL = logging.INFO
INPUT_FILENAME = "3.in"
IS_PART_TWO = True

logging.basicConfig(level=LOG_LEVEL, format="%(asctime)s - %(levelname)s - %(message)s")
log = logging.getLogger(__name__)

# a square = corner (i, j) + edge vector v = (a, b), with a >= 1, b >= 0
# w = v rotated 90 deg = (-b, a)
# corners: p, p+v, p+v+w, p+w
# part 1: b = 0 only (axis-aligned), part 2: all b
# each row is a bitmask, so all j are checked at once: O(n^3) instead of O(n^4)

if __name__ == "__main__":
    with open(INPUT_FILENAME, "r") as f:
        grid: List[str] = [line.strip() for line in f if line.strip()]
    N = len(grid)
    rows: List[int] = [sum(1 << j for j, ch in enumerate(line) if ch == '#') for line in grid]
    cnt = 0
    for a in range(1, N):
        b_values = range(N - a) if IS_PART_TWO else [0]
        for b in b_values:
            for i in range(b, N - a):
                m = rows[i] & (rows[i + a] >> b) & (rows[i + a - b] >> (a + b)) & (rows[i - b] >> a)
                cnt += m.bit_count()
    log.info(cnt)
