import test from "node:test";

import { Random, equal, permutations, range, within } from "./helpers.js";
import { minimumEffort } from "./solution.js";

test("examples", () => {
  equal(minimumEffort([[1, 2], [2, 4], [4, 8]]), 8);
  equal(minimumEffort([[1, 3], [2, 4], [10, 11], [10, 12], [8, 9]]), 32);
  equal(minimumEffort([[1, 7], [2, 8], [3, 9], [4, 10], [5, 11], [6, 12]]), 27);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const tasks = range(r.int(1, 6)).map(() => {
      const minimum = r.int(1, 10);
      return [r.int(1, minimum), minimum];
    });
    let best = Infinity;
    for (const order of permutations(tasks)) {
      let energy = 0;
      for (const [actual, minimum] of order.reverse()) energy = Math.max(energy + actual, minimum);
      best = Math.min(best, energy);
    }
    equal(minimumEffort(tasks), best, tasks);
  }
});

test("large", () => {
  equal(within(2000, () => minimumEffort(Array(100000).fill([10000, 10000]))), 1e9);
  equal(within(2000, () => minimumEffort(range(100000).map((i) => [1, 1 + (i % 10000)]))), 100000);
});
