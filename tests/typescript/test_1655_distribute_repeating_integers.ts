import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { canDistribute } from "./solution.js";

function brute(stocks: number[], quantity: number[]): boolean {
  if (quantity.length === 0) return true;
  return stocks.some((stock, i) => stock >= quantity[0] && brute(stocks.with(i, stock - quantity[0]), quantity.slice(1)));
}

test("examples", () => {
  equal(canDistribute([1, 2, 3, 4], [2]), false);
  equal(canDistribute([1, 2, 3, 3], [2]), true);
  equal(canDistribute([1, 1, 2, 2], [2, 2]), true);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const stocks = r.ints(r.int(1, 5), 1, 7);
    const nums = r.shuffle(stocks.flatMap((count, value) => Array<number>(count).fill(value + 1)));
    const quantity = r.ints(r.int(1, 5), 1, r.pick([3, 7]));
    equal(canDistribute(nums, quantity), brute(stocks, quantity), [nums, quantity]);
  }
});

test("large", () => {
  const nums = range(100000).map((i) => 1 + (i % 50));
  equal(within(2000, () => canDistribute(nums, Array(10).fill(2000))), true);
  equal(within(2000, () => canDistribute(nums, [2001, ...Array(9).fill(1)])), false);
  equal(within(2000, () => canDistribute(Array(100000).fill(1), Array(10).fill(10001))), false);
});
