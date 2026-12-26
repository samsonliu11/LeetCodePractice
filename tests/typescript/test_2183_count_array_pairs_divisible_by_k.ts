import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { countPairs } from "./solution.js";

test("examples", () => {
  equal(countPairs([1, 2, 3, 4, 5], 2), 7);
  equal(countPairs([1, 2, 3, 4], 5), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const nums = r.ints(r.int(1, 12), 1, r.pick([12, 100000]));
    const k = r.pick([r.int(1, 30), 720, 100000]);
    let count = 0;
    for (let i = 0; i < nums.length; i++) for (let j = 0; j < i; j++) if ((nums[i] * nums[j]) % k === 0) count++;
    equal(countPairs(nums, k), count, [nums, k]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => countPairs(Array(n).fill(83160), 83160)), (n * (n - 1)) / 2);
  equal(within(2000, () => countPairs(range(n, 1), 99991)), n - 1);
});
