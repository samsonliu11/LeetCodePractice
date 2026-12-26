import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minTaps } from "./solution.js";

test("examples", () => {
  equal(minTaps(5, [3, 4, 1, 1, 0, 0]), 1);
  equal(minTaps(3, [0, 0, 0, 0]), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const n = r.int(1, 9);
    const ranges = r.ints(n + 1, 0, r.pick([1, 2, 4]));
    let best = Infinity;
    for (let mask = 0; mask < 1 << (n + 1); mask++) {
      const open = range(n + 1).filter((i) => (mask >> i) & 1);
      const wet = range(n).every((x) => open.some((i) => i - ranges[i] <= x && x + 1 <= i + ranges[i]));
      if (wet) best = Math.min(best, open.length);
    }
    equal(minTaps(n, ranges), best === Infinity ? -1 : best, [n, ranges]);
  }
});

test("large", () => {
  equal(within(2000, () => minTaps(10000, Array(10001).fill(100))), 50);
  equal(within(2000, () => minTaps(10000, Array(10001).fill(1))), 5000);
  equal(within(2000, () => minTaps(10000, Array(10001).fill(0).fill(1, 0, 9999))), -1);
});
