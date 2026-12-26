import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { jobScheduling } from "./solution.js";

test("examples", () => {
  equal(jobScheduling([1, 2, 3, 3], [3, 4, 5, 6], [50, 10, 40, 70]), 120);
  equal(jobScheduling([1, 2, 3, 4, 6], [3, 5, 10, 6, 9], [20, 20, 100, 70, 60]), 150);
  equal(jobScheduling([1, 1, 1], [2, 3, 4], [5, 6, 4]), 6);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const n = r.int(1, 8);
    const start = r.ints(n, 1, 10);
    const end = start.map((time) => time + r.int(1, 5));
    const profit = r.ints(n, 1, 10);
    let best = 0;
    for (let mask = 0; mask < 1 << n; mask++) {
      const jobs = range(n).filter((i) => (mask >> i) & 1);
      if (jobs.every((i) => jobs.every((j) => i === j || end[i] <= start[j] || end[j] <= start[i]))) {
        best = Math.max(best, jobs.reduce((sum, i) => sum + profit[i], 0));
      }
    }
    equal(jobScheduling(start, end, profit), best, [start, end, profit]);
  }
});

test("large", () => {
  const n = 50000;
  equal(within(2000, () => jobScheduling(range(n, 1), range(n, 2), Array(n).fill(10000))), 5e8);
  equal(within(2000, () => jobScheduling(Array(n).fill(1), Array(n).fill(1e9), range(n).map((i) => 1 + (i % 10000)))), 10000);
});
