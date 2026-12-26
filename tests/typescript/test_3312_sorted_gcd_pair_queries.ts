import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { gcdValues } from "./solution.js";

test("examples", () => {
  equal(gcdValues([2, 3, 4], [0, 2, 2]), [1, 2, 2]);
  equal(gcdValues([4, 4, 2, 1], [5, 3, 1, 0]), [4, 2, 1, 1]);
  equal(gcdValues([2, 2], [0, 0]), [2, 2]);
});

test("random", () => {
  const r = new Random();
  const gcd = (a: number, b: number): number => (b === 0 ? a : gcd(b, a % b));
  for (let round = 0; round < 1000; round++) {
    const nums = r.ints(r.int(2, 9), 1, r.pick([6, 30, 50000]));
    const values = sorted(nums.flatMap((a, i) => nums.slice(0, i).map((b) => gcd(a, b))));
    equal(gcdValues(nums, r.shuffle(range(values.length))).length, values.length);
    equal(gcdValues(nums, range(values.length)), values, nums);
  }
});

test("large", () => {
  const n = 100000;
  const last = (n * (n - 1)) / 2 - 1;
  equal(within(2000, () => gcdValues(Array(n).fill(50000), Array(n).fill(last))), Array(n).fill(50000));
  equal(within(2000, () => gcdValues(range(n).map((i) => 1 + (i % 50000)), [0, last, last - 1, last - 2])), [1, 50000, 49999, 49998]);
});
