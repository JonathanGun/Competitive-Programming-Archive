from typing import Iterator, List, Tuple
from collections import deque
import logging

LOG_LEVEL = logging.INFO
INPUT_FILENAME = "5.in"
IS_PART_TWO = True
NUM_ITER = 3
MAX_DISPLAY = 9999  # part two: screen shows at most four digits

logging.basicConfig(level=LOG_LEVEL, format="%(asctime)s - %(levelname)s - %(message)s")
log = logging.getLogger(__name__)

# button lists
appends: List[int] = []
multiplies: List[int] = []
divides: List[int] = []
replaces: List[Tuple[str, str]] = []
hasOct: bool = False
hasBksp: bool = False


def press_all(cur: int) -> Iterator[int]:
    """Yield the value shown after pressing each button once, starting from cur."""
    for btn in appends:
        yield cur * 10 + btn
    for btn in multiplies:
        yield cur * btn
    for btn in divides:
        yield cur // btn
    for a, b in replaces:
        yield int(str(cur).replace(a, b))
    if hasOct:
        yield int(format(cur, "o"))
    if hasBksp:
        yield cur // 10


if __name__ == "__main__":
    with open(INPUT_FILENAME, "r") as f:
        buttons = [x.lstrip("[").rstrip("]") for x in f.read().strip().split("] [")]
    N = len(buttons)

    log.debug(N**NUM_ITER)
    log.debug(buttons)

    try:
        for button in buttons:
            if button == "oct":
                hasOct = True
                continue
            if button == "bksp":
                hasBksp = True
                continue
            if button[0] == "*":
                multiplies.append(int(button[1:]))
                continue
            if button[0] == "/":
                divides.append(int(button[1:]))
                continue
            if (xy := button.split("->")) and len(xy) > 1:
                replaces.append((xy[0], xy[1]))
                continue
            appends.append(int(button))
    except Exception:
        log.exception("button parsing error")
        exit(1)

    log.debug(appends)
    log.debug(multiplies)
    log.debug(divides)
    log.debug(replaces)
    log.debug("hasOct: " + str(hasOct))
    log.debug("hasBksp: " + str(hasBksp))

    if not IS_PART_TWO:
        nums = {0}
        for i in range(NUM_ITER):
            nums_cur = set()
            for cur in nums:
                nums_cur.update(press_all(cur))
            log.debug(f"{i}: {nums} -> {nums_cur}")
            nums = nums_cur
        log.info(sum(nums))
    else:
        # BFS over every reachable display value. A press that would go past
        # four digits does nothing, so the screen keeps the current value,
        # which is already counted. That means we can just skip the press.
        seen = {0}
        queue = deque([0])
        while queue:
            cur = queue.popleft()
            for nxt in press_all(cur):
                if nxt > MAX_DISPLAY or nxt in seen:
                    continue
                seen.add(nxt)
                queue.append(nxt)
        log.debug(f"{len(seen)} reachable values")
        log.info(sum(seen))
