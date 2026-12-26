import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { countTriplets } from "./solution.js";

test("examples", () => {
  equal(countTriplets([2, 1, 3]), 12);
  equal(countTriplets([0, 0, 0]), 27);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 60; round++) {
    const nums = r.ints(r.int(1, 12), 0, r.pick([3, 15, 65535]));
    let count = 0;
    for (const a of nums) for (const b of nums) for (const c of nums) if ((a & b & c) === 0) count++;
    equal(countTriplets(nums), count, nums);
  }
});

test("large", () => {
  equal(within(2000, () => countTriplets(Array(1000).fill(0))), 1e9);
  equal(within(2000, () => countTriplets(Array(1000).fill(65535))), 0);
});
