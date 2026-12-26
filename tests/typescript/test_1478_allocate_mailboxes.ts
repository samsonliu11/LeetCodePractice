import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minDistance } from "./solution.js";

function brute(houses: number[], k: number): number {
  let best = Infinity;
  // Some optimal solution puts every mailbox at a house.
  for (let mask = 1; mask < 1 << houses.length; mask++) {
    const boxes = houses.filter((_, i) => (mask >> i) & 1);
    if (boxes.length > k) continue;
    best = Math.min(best, houses.reduce((sum, house) => sum + Math.min(...boxes.map((box) => Math.abs(box - house))), 0));
  }
  return best;
}

test("examples", () => {
  equal(minDistance([1, 4, 8, 10, 20], 3), 5);
  equal(minDistance([2, 3, 5, 12, 18], 2), 9);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const houses = r.shuffle(range(r.pick([10, 40]), 1)).slice(0, r.int(1, 8));
    const k = r.int(1, houses.length);
    equal(minDistance(houses, k), brute(houses, k), [houses, k]);
  }
});

test("large", () => {
  const houses = range(100).map((i) => 10000 - 100 * i);
  equal(within(2000, () => minDistance(houses, 1)), 250000);
  equal(within(2000, () => minDistance(houses, 100)), 0);
  equal(within(2000, () => minDistance(houses, 50)), 5000);
});
