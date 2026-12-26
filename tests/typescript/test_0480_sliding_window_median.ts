import test from "node:test";

import { Random, close, equal, range, sorted, within } from "./helpers.js";
import { medianSlidingWindow } from "./solution.js";

test("examples", () => {
  close(medianSlidingWindow([1, 3, -1, -3, 5, 3, 6, 7], 3), [1.0, -1.0, -1.0, 3.0, 5.0, 6.0]);
  close(medianSlidingWindow([1, 2, 3, 4, 2, 3, 1, 4, 2], 3), [2.0, 3.0, 3.0, 3.0, 2.0, 3.0, 2.0]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const limit = r.pick([2, 10, 2 ** 31 - 1]);
    const nums = r.ints(r.int(1, 14), -limit, limit);
    const k = r.int(1, nums.length);
    const expected = range(nums.length - k + 1).map((i) => {
      const window = sorted(nums.slice(i, i + k));
      return (window[(k - 1) >> 1] + window[k >> 1]) / 2;
    });
    close(medianSlidingWindow(nums, k), expected, 1e-9, [nums, k]);
  }
});

test("large", () => {
  const n = 100000;
  const low = -(2 ** 31);
  equal(within(2000, () => medianSlidingWindow(Array(n).fill(low), n / 2)), Array(n / 2 + 1).fill(low));
  equal(within(2000, () => medianSlidingWindow(range(n), n / 2)), range(n / 2 + 1).map((i) => i + n / 4 - 0.5));
  equal(within(2000, () => medianSlidingWindow(range(n).reverse(), 1)), range(n).reverse());
});
