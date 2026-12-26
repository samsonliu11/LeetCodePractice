import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { isGoodArray } from "./solution.js";

test("examples", () => {
  equal(isGoodArray([12, 5, 7, 23]), true);
  equal(isGoodArray([29, 6, 10]), true);
  equal(isGoodArray([3, 6]), false);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const factor = r.pick([1, 1, 2, 3]);
    const nums = r.ints(r.int(1, 5), 1, 30).map((value) => value * factor);
    const good = !range(100, 2).some((divisor) => nums.every((value) => value % divisor === 0));
    equal(isGoodArray(nums), good, nums);
  }
});

test("large", () => {
  const nums = range(100000).map((i) => 999999000 - 6 * i);
  equal(within(2000, () => isGoodArray(nums)), false);
  equal(within(2000, () => isGoodArray([...nums.slice(1), 999999937])), true);
  equal(isGoodArray([1000000000]), false);
});
