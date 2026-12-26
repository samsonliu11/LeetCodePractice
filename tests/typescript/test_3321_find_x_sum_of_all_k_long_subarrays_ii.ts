import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { findXSum } from "./solution.js";

test("examples", () => {
  equal(findXSum([1, 1, 2, 2, 3, 4, 2, 3], 6, 2), [6, 10, 12]);
  equal(findXSum([3, 8, 7, 8, 7, 5], 2, 2), [11, 15, 15, 15, 12]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const nums = r.ints(r.int(1, 14), 1, r.pick([2, 4, 9]));
    const k = r.int(1, nums.length);
    const x = r.int(1, k);
    const expected = range(nums.length - k + 1).map((i) => {
      const window = nums.slice(i, i + k);
      const count = (value: number): number => window.filter((other) => other === value).length;
      const kept = [...new Set(window)].sort((a, b) => count(b) - count(a) || b - a).slice(0, x);
      return kept.reduce((sum, value) => sum + value * count(value), 0);
    });
    equal(findXSum(nums, k, x), expected, [nums, k, x]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => findXSum(Array(n).fill(1e9), n / 2, 1)), Array(n / 2 + 1).fill(5e13));
  const distinct = within(2000, () => findXSum(range(n, 1), 1000, 10));
  equal([distinct[0], distinct.length], [9955, n - 999]);
});
