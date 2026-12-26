import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { maxSlidingWindow } from "./solution.js";

test("examples", () => {
  equal(maxSlidingWindow([1, 3, -1, -3, 5, 3, 6, 7], 3), [3, 3, 5, 5, 6, 7]);
  equal(maxSlidingWindow([1], 1), [1]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const nums = r.ints(r.int(1, 14), -r.pick([1, 5, 10000]), 5);
    const k = r.int(1, nums.length);
    equal(maxSlidingWindow(nums, k), range(nums.length - k + 1).map((i) => Math.max(...nums.slice(i, i + k))), [nums, k]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => maxSlidingWindow(range(n).map((i) => 1 - (i % 10001)), n / 2)), Array(n / 2 + 1).fill(1));
  equal(within(2000, () => maxSlidingWindow(range(n).map((i) => Math.floor(i / 10)), n)), [9999]);
});
