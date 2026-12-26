import test from "node:test";

import { Random, equal, range, tuples, within } from "./helpers.js";
import { maximumANDSum } from "./solution.js";

test("examples", () => {
  equal(maximumANDSum([1, 2, 3, 4, 5, 6], 3), 9);
  equal(maximumANDSum([1, 3, 10, 4, 7, 1], 9), 24);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const numSlots = r.int(1, 5);
    const nums = r.ints(r.int(1, Math.min(6, 2 * numSlots)), 1, 15);
    let best = 0;
    for (const slots of tuples(range(numSlots, 1), nums.length)) {
      if (slots.some((slot) => slots.filter((other) => other === slot).length > 2)) continue;
      best = Math.max(best, slots.reduce((sum, slot, i) => sum + (slot & nums[i]), 0));
    }
    equal(maximumANDSum(nums, numSlots), best, [nums, numSlots]);
  }
});

test("large", () => {
  equal(within(2000, () => maximumANDSum(Array(18).fill(15), 9)), 90);
  equal(within(2000, () => maximumANDSum([15], 9)), 9);
});
