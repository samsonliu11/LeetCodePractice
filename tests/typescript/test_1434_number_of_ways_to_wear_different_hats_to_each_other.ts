import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { numberWays } from "./solution.js";

function brute(hats: number[][], used: number[] = []): number {
  if (hats.length === 0) return 1;
  return hats[0].reduce((sum, hat) => sum + (used.includes(hat) ? 0 : brute(hats.slice(1), [...used, hat])), 0);
}

test("examples", () => {
  equal(numberWays([[3, 4], [4, 5], [5]]), 1);
  equal(numberWays([[3, 5, 1], [3, 5]]), 4);
  equal(numberWays([[1, 2, 3, 4], [1, 2, 3, 4], [1, 2, 3, 4], [1, 2, 3, 4]]), 24);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const hats = range(r.int(1, 5)).map(() => r.shuffle(range(6, r.pick([1, 35]))).slice(0, r.int(1, 5)));
    equal(numberWays(hats), brute(hats), hats);
  }
});

test("large", () => {
  const expected = range(10, 31).reduce((product, x) => (product * BigInt(x)) % 1000000007n, 1n);
  equal(within(2000, () => numberWays(Array(10).fill(range(40, 1)))), Number(expected));
});
