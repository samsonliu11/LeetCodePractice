import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { connectTwoGroups } from "./solution.js";

test("examples", () => {
  equal(connectTwoGroups([[15, 96], [36, 2]]), 17);
  equal(connectTwoGroups([[1, 3, 5], [4, 1, 1], [1, 5, 3]]), 4);
  equal(connectTwoGroups([[2, 5, 1], [3, 4, 7], [8, 1, 2], [6, 2, 4], [3, 8, 8]]), 10);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const b = r.int(1, 3);
    const a = r.int(b, 4);
    const cost = range(a).map(() => r.ints(b, 0, r.pick([3, 100])));
    let best = Infinity;
    for (let mask = 0; mask < 1 << (a * b); mask++) {
      const used = (i: number, j: number): boolean => ((mask >> (i * b + j)) & 1) === 1;
      if (!range(a).every((i) => range(b).some((j) => used(i, j)))) continue;
      if (!range(b).every((j) => range(a).some((i) => used(i, j)))) continue;
      best = Math.min(best, range(a * b).reduce((sum, e) => sum + ((mask >> e) & 1) * cost[Math.floor(e / b)][e % b], 0));
    }
    equal(connectTwoGroups(cost), best, cost);
  }
});

test("large", () => {
  equal(within(2000, () => connectTwoGroups(range(12).map(() => Array(12).fill(100)))), 1200);
  equal(within(2000, () => connectTwoGroups(range(12).map((i) => range(12).map((j) => (i === 0 || j === 0 ? 1 : 100))))), 22);
});
