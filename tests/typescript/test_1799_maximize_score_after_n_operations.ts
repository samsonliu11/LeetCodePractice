import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { maxScore } from "./solution.js";

const gcd = (a: number, b: number): number => (b === 0 ? a : gcd(b, a % b));

function brute(nums: number[], turn = 1): number {
  let best = 0;
  for (let i = 0; i < nums.length; i++) {
    for (let j = 0; j < i; j++) {
      const rest = nums.filter((_, at) => at !== i && at !== j);
      best = Math.max(best, turn * gcd(nums[i], nums[j]) + brute(rest, turn + 1));
    }
  }
  return best;
}

test("examples", () => {
  equal(maxScore([1, 2]), 1);
  equal(maxScore([3, 4, 6, 8]), 11);
  equal(maxScore([1, 2, 3, 4, 5, 6]), 14);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 150; round++) {
    const nums = r.ints(2 * r.int(1, 3), 1, r.pick([10, 60, 1000000]));
    equal(maxScore(nums), brute(nums), nums);
  }
});

test("large", () => {
  equal(within(2000, () => maxScore(Array(14).fill(1000000))), 28000000);
  equal(within(2000, () => maxScore([2, 2, 3, 3, 5, 5, 7, 7, 11, 11, 13, 13, 17, 17])), 2 + 6 + 15 + 28 + 55 + 78 + 119);
});
