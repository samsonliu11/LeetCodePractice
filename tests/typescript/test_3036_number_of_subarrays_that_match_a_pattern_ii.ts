import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { countMatchingSubarrays } from "./solution.js";

test("examples", () => {
  equal(countMatchingSubarrays([1, 2, 3, 4, 5, 6], [1, 1]), 4);
  equal(countMatchingSubarrays([1, 4, 4, 1, 3, 5, 5, 3], [1, 0, -1]), 2);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 4000; round++) {
    const nums = r.ints(r.int(2, 14), 1, 3);
    const pattern = r.ints(r.int(1, Math.min(4, nums.length - 1)), -1, 1);
    const expected = range(nums.length - pattern.length).filter((i) =>
      pattern.every((trend, k) => Math.sign(nums[i + k + 1] - nums[i + k]) === trend)).length;
    equal(countMatchingSubarrays(nums, pattern), expected, [nums, pattern]);
  }
});

test("large", () => {
  const flat = Array<number>(1e6).fill(1e9);
  equal(within(1000, () => countMatchingSubarrays(flat, Array(5e5).fill(0))), 5e5);
  equal(within(1000, () => countMatchingSubarrays(flat, [...Array<number>(5e5).fill(0), 1])), 0);
  equal(within(1000, () => countMatchingSubarrays(range(1e6, 1), Array(999999).fill(1))), 1);
});
