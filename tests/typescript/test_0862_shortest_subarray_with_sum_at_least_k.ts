import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { shortestSubarray } from "./solution.js";

test("examples", () => {
  equal(shortestSubarray([1], 1), 1);
  equal(shortestSubarray([1, 2], 4), -1);
  equal(shortestSubarray([2, -1, 2], 3), 3);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 4000; round++) {
    const nums = r.ints(r.int(1, 12), -r.pick([2, 10]), 10);
    const k = r.int(1, r.pick([5, 30]));
    let best = Infinity;
    for (let i = 0; i < nums.length; i++) {
      for (let j = i, sum = 0; j < nums.length; j++) {
        sum += nums[j];
        if (sum >= k) best = Math.min(best, j - i + 1);
      }
    }
    equal(shortestSubarray(nums, k), best === Infinity ? -1 : best, [nums, k]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => shortestSubarray(Array(n).fill(100000), 1e9)), 10000);
  equal(within(2000, () => shortestSubarray(range(n).map((i) => (i % 2 ? -1 : 2)), n / 2 + 1)), n - 1);
  equal(within(2000, () => shortestSubarray(Array(n).fill(-1), 1)), -1);
});
