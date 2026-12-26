import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { maximumStrength } from "./solution.js";

function brute(nums: number[], k: number): number {
  const solve = (from: number, factor: number): number => {
    if (factor === 0) return 0;
    let best = -Infinity;
    for (let start = from; start < nums.length; start++) {
      let sum = 0;
      for (let end = start; end < nums.length; end++) {
        sum += nums[end];
        best = Math.max(best, (factor % 2 ? 1 : -1) * factor * sum + solve(end + 1, factor - 1));
      }
    }
    return best;
  };
  return solve(0, k);
}

test("examples", () => {
  equal(maximumStrength([1, 2, 3, -1, 2], 3), 22);
  equal(maximumStrength([12, -2, -2, -2, -2], 5), 64);
  equal(maximumStrength([-1, -2, -3], 1), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const limit = r.pick([2, 10, 1000000000]);
    const nums = r.ints(r.int(1, 8), -limit, limit);
    const k = 1 + 2 * r.int(0, (nums.length - 1) >> 1);
    equal(maximumStrength(nums, k), brute(nums, k), [nums, k]);
  }
});

test("large", () => {
  equal(within(2000, () => maximumStrength(Array(10000).fill(1e9), 1)), 1e13);
  equal(within(2000, () => maximumStrength(Array(10000).fill(-1e9), 1)), -1e9);
  // The weights 999 - 998 + ... + 1 add up to 500 when every element is used once.
  equal(within(2000, () => maximumStrength(Array(999).fill(-1e9), 999)), -5e11);
});

test("cancelling huge partial sums stay exact", () => {
  // All 999 single elements are forced, so the result is the alternating weighted sum itself.
  const nums = range(999).map((i) => (i < 500 ? 1 : -1) * (i % 2 ? -1 : 1) * (1e9 - i));
  const exact = nums.reduce((sum, value, i) => sum + BigInt((i % 2 ? -1 : 1) * (999 - i)) * BigInt(value), 0n);
  equal(maximumStrength(nums, 999), Number(exact));
});
