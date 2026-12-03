from typing import List
import logging
from collections import Counter
import math

LOG_LEVEL = logging.INFO
INPUT_FILENAME = "1a.test"
N = 3
IS_PART_TWO = True

logging.basicConfig(level=LOG_LEVEL, format="%(asctime)s - %(levelname)s - %(message)s")
log = logging.getLogger(__name__)


if __name__ == "__main__":
    ids: List[int] = []
    with open(INPUT_FILENAME, "r") as f:
        ids = [int(line) for line in f.readlines()]
    sorted_ids = sorted(Counter(ids).items(), key=lambda x:x[1], reverse=not IS_PART_TWO)
    log.info(math.prod([x[0] for x in sorted_ids[:N]]))
