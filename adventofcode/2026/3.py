from typing import List
import logging

LOG_LEVEL = logging.DEBUG
INPUT_FILENAME = "3.in"
IS_PART_TWO = True

logging.basicConfig(level=LOG_LEVEL, format="%(asctime)s - %(levelname)s - %(message)s")
log = logging.getLogger(__name__)

# brute force for n = 141 (input size) will have 924490 possibilities
# formula:  f(n) = (n-1)^2+(n-2)^2+...1^2
# closed form: (n-1) * n * (2n - 1) / 6
# the 4 points needs to be checked:
# iterate from top left corner to (n-1, n-1)
# iterate to every size (s) from 1..(n-i)
# take the points:
# a) diagonal (i+s, i+s)
# b) top right (i+s, i)
# c) bottom left (i, i+s)
# complexity O(n^3)


def is_square(grid: List[str], points) -> bool:
    return all(grid[r][c] == "#" for r, c in points)


if __name__ == "__main__":
    with open(INPUT_FILENAME, "r") as f:
        grid: List[str] = [line.strip() for line in f if line.strip()]
    N = len(grid)
    log.debug(N)
    cnt = 0

    # for part 1, the `a` and `b` loop should be `1`. so no added complexity
    for a in range(1, N):
        b_values = range(N - a) if IS_PART_TWO else [0]
        for b in b_values:
            for i in range(b, N - a):
                for j in range(0, N - a - b):
                    points = [(i, j), (i + a, j + b), (i + a - b, j + b + a), (i - b, j + a)]
                    cnt += all(grid[ii][jj] == '#' for ii, jj in points)
    log.info(cnt)
