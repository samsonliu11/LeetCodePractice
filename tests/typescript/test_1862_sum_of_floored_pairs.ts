import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { sumOfFlooredPairs } from "./solution.js";

test("examples", () => {
  equal(sumOfFlooredPairs([2, 5, 9]), 10);
  equal(sumOfFlooredPairs([7, 7, 7, 7, 7, 7, 7]), 49);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const nums = r.ints(r.int(1, 15), 1, r.pick([5, 50, 1000]));
    const expected = nums.reduce((sum, a) => sum + nums.reduce((part, b) => part + Math.floor(a / b), 0), 0);
    equal(sumOfFlooredPairs(nums), expected, nums);
  }
});

test("large", () => {
  const n = 100000;
  const half = Array<number>(n).fill(1).fill(n, n / 2);
  // 2 * 2500000000 equal pairs and 2500000000 pairs with quotient n.
  equal(within(2000, () => sumOfFlooredPairs(half)), Number((2500000000n * 100002n) % 1000000007n));
  within(2000, () => sumOfFlooredPairs(range(n, 1)));
});
