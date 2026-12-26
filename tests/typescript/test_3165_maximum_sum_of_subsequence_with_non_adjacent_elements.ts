import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { maximumSumSubsequence } from "./solution.js";

test("examples", () => {
  equal(maximumSumSubsequence([3, 5, 9], [[1, -2], [0, -3]]), 21);
  equal(maximumSumSubsequence([0, -1], [[0, -5]]), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const nums = r.ints(r.int(1, 10), -10, 10);
    const queries = range(r.int(1, 6)).map(() => [r.int(0, nums.length - 1), r.int(-10, 10)]);
    const current = [...nums];
    let expected = 0;
    for (const [position, value] of queries) {
      current[position] = value;
      let best = 0;
      for (let mask = 0; mask < 1 << nums.length; mask++) {
        if ((mask & (mask >> 1)) === 0) best = Math.max(best, current.reduce((sum, x, i) => sum + ((mask >> i) & 1) * x, 0));
      }
      expected += best;
    }
    equal(maximumSumSubsequence(nums, queries), expected, [nums, queries]);
  }
});

test("large", () => {
  const n = 50000;
  const nums = Array<number>(n).fill(1e5);
  const queries = range(n).map((i) => [i, 1e5]);
  equal(within(2000, () => maximumSumSubsequence(nums, queries)), Number((50000n * 2500000000n) % 1000000007n));
});
