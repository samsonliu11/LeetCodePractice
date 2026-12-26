import test from "node:test";

import { Random, equal, ok, range, sorted, within } from "./helpers.js";
import { findKthSmallest } from "./solution.js";

test("examples", () => {
  equal(findKthSmallest([3, 6, 9], 3), 9);
  equal(findKthSmallest([5, 2], 7), 12);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const coins = r.shuffle(range(25, 1)).slice(0, r.int(1, 7));
    const k = r.int(1, 60);
    const amounts = new Set(coins.flatMap((coin) => range(k, 1).map((times) => coin * times)));
    equal(findKthSmallest(coins, k), sorted(amounts)[k - 1], [coins, k]);
  }
});

test("large", () => {
  equal(within(2000, () => findKthSmallest([25], 2e9)), 5e10);
  // Of 26771144400 consecutive amounts, the multiples of one of these primes repeat with the period.
  const coins = [11, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 10];
  const amount = within(2000, () => findKthSmallest(coins, 2e9));
  ok(coins.some((coin) => amount % coin === 0), amount);
  equal(findKthSmallest([1, 2, 3], 2e9), 2e9);
});
