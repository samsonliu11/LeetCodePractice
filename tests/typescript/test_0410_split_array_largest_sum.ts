import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { splitArray } from "./solution.js";

function brute(nums: number[], k: number): number {
  if (k === 1) return nums.reduce((a, b) => a + b, 0);
  let best = Infinity;
  for (let i = 1; i <= nums.length - k + 1; i++) {
    best = Math.min(best, Math.max(brute(nums.slice(0, i), 1), brute(nums.slice(i), k - 1)));
  }
  return best;
}

test("examples", () => {
  equal(splitArray([7, 2, 5, 10, 8], 2), 18);
  equal(splitArray([1, 2, 3, 4, 5], 2), 9);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const nums = r.ints(r.int(1, 9), 0, r.pick([1, 10, 1000000]));
    const k = r.int(1, nums.length);
    equal(splitArray(nums, k), brute(nums, k), [nums, k]);
  }
});

test("large", () => {
  equal(within(2000, () => splitArray(Array(1000).fill(1e6), 50)), 2e7);
  equal(splitArray(Array(1000).fill(0), 50), 0);
});
