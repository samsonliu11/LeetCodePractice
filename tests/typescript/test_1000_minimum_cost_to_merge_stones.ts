import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { mergeStones } from "./solution.js";

function brute(stones: number[], k: number): number {
  if (stones.length === 1) return 0;
  let best = Infinity;
  for (let i = 0; i + k <= stones.length; i++) {
    const sum = stones.slice(i, i + k).reduce((a, b) => a + b, 0);
    best = Math.min(best, sum + brute(stones.toSpliced(i, k, sum), k));
  }
  return best;
}

test("examples", () => {
  equal(mergeStones([3, 2, 4, 1], 2), 20);
  equal(mergeStones([3, 2, 4, 1], 3), -1);
  equal(mergeStones([3, 5, 1, 2, 6], 3), 25);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const stones = r.ints(r.int(1, 8), 1, r.pick([3, 100]));
    const k = r.int(2, 5);
    const expected = brute(stones, k);
    equal(mergeStones(stones, k), expected === Infinity ? -1 : expected, [stones, k]);
  }
});

test("large", () => {
  // Piles of 1 merged as a balanced tree: 28 leaves at depth 5 and 2 at depth 4... all cost depth.
  equal(within(2000, () => mergeStones(Array(30).fill(100), 2)), 100 * (28 * 5 + 2 * 4));
  equal(mergeStones(Array(30).fill(100), 30), 3000);
  equal(mergeStones([5], 30), 0);
});
