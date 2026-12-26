import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { findMaximizedCapital } from "./solution.js";

function brute(k: number, w: number, profits: number[], capital: number[], done = 0): number {
  if (k === 0) return w;
  let best = w;
  profits.forEach((profit, i) => {
    if (!((done >> i) & 1) && capital[i] <= w) best = Math.max(best, brute(k - 1, w + profit, profits, capital, done | (1 << i)));
  });
  return best;
}

test("examples", () => {
  equal(findMaximizedCapital(2, 0, [1, 2, 3], [0, 1, 1]), 4);
  equal(findMaximizedCapital(3, 0, [1, 2, 3], [0, 1, 2]), 6);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 5);
    const profits = r.ints(n, 0, 5);
    const capital = r.ints(n, 0, 12);
    const [k, w] = [r.int(1, 6), r.int(0, 4)];
    equal(findMaximizedCapital(k, w, profits, capital), brute(k, w, profits, capital), [k, w, profits, capital]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => findMaximizedCapital(n, 0, Array(n).fill(10000), range(n).map((i) => 10000 * i))), 1e9);
  equal(within(2000, () => findMaximizedCapital(n, 0, range(n).map((i) => i % 10001), Array(n).fill(1))), 0);
});
