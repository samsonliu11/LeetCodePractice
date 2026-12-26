import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { findMinimumTime } from "./solution.js";

test("examples", () => {
  equal(findMinimumTime([[2, 3, 1], [4, 5, 1], [1, 5, 2]]), 2);
  equal(findMinimumTime([[1, 3, 2], [2, 5, 3], [5, 6, 2]]), 4);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const tasks = range(r.int(1, 6)).map(() => {
      const [start, end] = sorted(r.ints(2, 1, 9));
      return [start, end, r.int(1, end - start + 1)];
    });
    let best = Infinity;
    for (let mask = 0; mask < 1 << 9; mask++) {
      const on = range(9, 1).filter((time) => (mask >> (time - 1)) & 1);
      if (on.length >= best) continue;
      const done = tasks.every(([start, end, duration]) => on.filter((time) => start <= time && time <= end).length >= duration);
      if (done) best = on.length;
    }
    equal(findMinimumTime(tasks), best, tasks);
  }
});

test("large", () => {
  equal(within(2000, () => findMinimumTime(range(2000, 1).map((end) => [1, end, end]))), 2000);
  equal(within(2000, () => findMinimumTime(Array(2000).fill([1, 2000, 1000]))), 1000);
});
