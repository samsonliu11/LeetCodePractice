import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minAbsDifference } from "./solution.js";

test("examples", () => {
  equal(minAbsDifference([5, -7, 3, 5], 6), 0);
  equal(minAbsDifference([7, -9, 15, -2], -5), 1);
  equal(minAbsDifference([1, 2, 3], -7), 7);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const limit = r.pick([5, 100, 10000000]);
    const nums = r.ints(r.int(1, 9), -limit, limit);
    const goal = r.int(-3 * limit, 3 * limit);
    let best = Infinity;
    for (let mask = 0; mask < 1 << nums.length; mask++) {
      best = Math.min(best, Math.abs(nums.reduce((sum, value, i) => sum + ((mask >> i) & 1) * value, 0) - goal));
    }
    equal(minAbsDifference(nums, goal), best, [nums, goal]);
  }
});

test("large", () => {
  equal(within(2000, () => minAbsDifference(Array(40).fill(1e7), 1e9)), 6e8);
  equal(within(2000, () => minAbsDifference(Array(40).fill(-1e7), 1e9)), 1e9);
  equal(within(2000, () => minAbsDifference(range(40).map((i) => (i % 2 ? 9999991 : -9999973)), 18 * 7)), 0);
});
