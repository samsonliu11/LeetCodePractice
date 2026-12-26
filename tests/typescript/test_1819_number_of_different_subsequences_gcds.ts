import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { countDifferentSubsequenceGCDs } from "./solution.js";

test("examples", () => {
  equal(countDifferentSubsequenceGCDs([6, 10, 3]), 5);
  equal(countDifferentSubsequenceGCDs([5, 15, 40, 5, 6]), 7);
});

test("random", () => {
  const r = new Random();
  const gcd = (a: number, b: number): number => (b === 0 ? a : gcd(b, a % b));
  for (let round = 0; round < 1500; round++) {
    const nums = r.ints(r.int(1, 8), 1, r.pick([10, 60, 300]));
    const reached = new Set<number>();
    for (const value of nums) for (const divisor of [0, ...reached]) reached.add(gcd(value, divisor));
    equal(countDifferentSubsequenceGCDs(nums), reached.size, nums);
  }
});

test("large", () => {
  // The values themselves and all divisors up to 66666, which have two consecutive multiples.
  equal(within(2000, () => countDifferentSubsequenceGCDs(range(100000, 100001))), 166666);
  equal(within(2000, () => countDifferentSubsequenceGCDs(range(100000, 1))), 100000);
  equal(countDifferentSubsequenceGCDs([200000]), 1);
});
