import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { maxCoins } from "./solution.js";

function brute(nums: number[]): number {
  return nums.reduce(
    (best, value, i) => Math.max(best, (nums[i - 1] ?? 1) * value * (nums[i + 1] ?? 1) + brute(nums.toSpliced(i, 1))),
    0,
  );
}

test("examples", () => {
  equal(maxCoins([3, 1, 5, 8]), 167);
  equal(maxCoins([1, 5]), 10);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 300; round++) {
    const nums = r.ints(r.int(1, 6), 0, r.pick([2, 10, 100]));
    equal(maxCoins(nums), brute(nums), nums);
  }
});

test("large", () => {
  // Bursting inwards keeps full products: 298 * 100^3 + 100^2 + 100.
  equal(within(2000, () => maxCoins(Array(300).fill(100))), 298010100);
  equal(maxCoins(Array(300).fill(0)), 0);
});
