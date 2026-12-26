import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minimumDifference } from "./solution.js";

test("examples", () => {
  equal(minimumDifference([3, 9, 7, 3]), 2);
  equal(minimumDifference([-36, 36]), 72);
  equal(minimumDifference([2, -1, 0, 4, -2, -9]), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 800; round++) {
    const n = r.int(1, 4);
    const limit = r.pick([5, 100, 10000000]);
    const nums = r.ints(2 * n, -limit, limit);
    const total = nums.reduce((a, b) => a + b, 0);
    let best = Infinity;
    for (let mask = 0; mask < 1 << (2 * n); mask++) {
      const part = nums.filter((_, i) => (mask >> i) & 1);
      if (part.length === n) best = Math.min(best, Math.abs(total - 2 * part.reduce((a, b) => a + b, 0)));
    }
    equal(minimumDifference(nums), best, nums);
  }
});

test("large", () => {
  equal(within(2000, () => minimumDifference(range(30).map((i) => (i < 15 ? 1e7 : -1e7)))), 2e7);
  // Seven copies of 2^23 split 4 to 3, and the 11 smallest powers join the four.
  equal(within(2000, () => minimumDifference(range(30).map((i) => 1 << Math.min(i, 23)))), 4095);
  equal(within(2000, () => minimumDifference(Array(30).fill(-1e7))), 0);
});
