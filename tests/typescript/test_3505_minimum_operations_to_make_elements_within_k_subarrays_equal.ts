import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minOperations } from "./solution.js";

function brute(nums: number[], x: number, k: number): number {
  if (k === 0) return 0;
  if (nums.length < x * k) return Infinity;
  const window = nums.slice(0, x);
  const cost = Math.min(...window.map((value) => window.reduce((sum, other) => sum + Math.abs(other - value), 0)));
  return Math.min(brute(nums.slice(1), x, k), cost + brute(nums.slice(x), x, k - 1));
}

test("examples", () => {
  equal(minOperations([5, -2, 1, 3, 7, 3, 6, 4, -1], 3, 2), 8);
  equal(minOperations([9, -2, -2, -2, 1, 5], 2, 2), 3);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const limit = r.pick([2, 10, 1000000]);
    const nums = r.ints(r.int(2, 14), -limit, limit);
    const x = r.int(2, nums.length);
    const k = r.int(1, Math.floor(nums.length / x));
    equal(minOperations(nums, x, k), brute(nums, x, k), [nums, x, k]);
  }
});

test("large", () => {
  const n = 100000;
  const alternating = range(n).map((i) => (i % 2 ? 1000000 : -1000000));
  equal(within(2000, () => minOperations(alternating, n, 1)), 1e11);
  equal(within(2000, () => minOperations(range(n), 6666, 15)), 15 * 3333 ** 2);
  equal(within(2000, () => minOperations(range(n).map((i) => -i), 2, 15)), 15);
});
