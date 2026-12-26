import test from "node:test";

import { Random, close, range, within } from "./helpers.js";
import { mincostToHireWorkers } from "./solution.js";

test("examples", () => {
  close(mincostToHireWorkers([10, 20, 5], [70, 50, 30], 2), 105.0);
  close(mincostToHireWorkers([3, 1, 10, 10, 1], [4, 8, 2, 2, 7], 3), 30.66667);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const n = r.int(1, 8);
    const quality = r.ints(n, 1, 12);
    const wage = r.ints(n, 1, 12);
    const k = r.int(1, n);
    let best = Infinity;
    for (let mask = 0; mask < 1 << n; mask++) {
      const group = range(n).filter((i) => (mask >> i) & 1);
      if (group.length !== k) continue;
      const rate = Math.max(...group.map((i) => wage[i] / quality[i]));
      best = Math.min(best, group.reduce((sum, i) => sum + rate * quality[i], 0));
    }
    close(mincostToHireWorkers(quality, wage, k), best, 1e-6, [quality, wage, k]);
  }
});

test("large", () => {
  const n = 10000;
  close(within(2000, () => mincostToHireWorkers(range(n, 1), Array(n).fill(10000), n)), 10000 * (n * (n + 1)) / 2, 1e-3);
});
