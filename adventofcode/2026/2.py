import logging
from collections import Counter

LOG_LEVEL = logging.INFO
INPUT_FILENAME = "2.in"
N = 3
IS_PART_TWO = True

logging.basicConfig(level=LOG_LEVEL, format="%(asctime)s - %(levelname)s - %(message)s")
log = logging.getLogger(__name__)

val = { c: i for i, c in enumerate("roygbv") }

if __name__ == "__main__":
    s: str = open(INPUT_FILENAME, "r").read()

    # greedy rearrange from r, v, b, g, y, o
    if IS_PART_TWO:
        counter = Counter(s)
        s = ""
        for c in ['r', 'v', 'b', 'g', 'y', 'o']:
            s += c * counter[c]

    ans = 0
    cur = 'r'
    for c in s:
        ans += (val[c] - val[cur] - 1) % len(val) + 1
        cur = c
    print(ans)

