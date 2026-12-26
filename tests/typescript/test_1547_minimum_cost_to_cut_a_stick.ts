import test from "node:test";

import { Random, equal, ok, permutations, range, within } from "./helpers.js";
import { minCost } from "./solution.js";

test("examples", () => {
  equal(minCost(7, [1, 3, 4, 5]), 16);
  equal(minCost(9, [5, 6, 1, 4, 2]), 22);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 200; round++) {
    const n = r.int(7, 30);
    const cuts = r.shuffle(range(n - 1, 1)).slice(0, r.int(1, 6));
    let best = Infinity;
    for (const order of permutations(cuts)) {
      const marks = [0, n];
      let cost = 0;
      for (const cut of order) {
        cost += Math.min(...marks.filter((mark) => mark > cut)) - Math.max(...marks.filter((mark) => mark < cut));
        marks.push(cut);
      }
      best = Math.min(best, cost);
    }
    equal(minCost(n, cuts), best, [n, cuts]);
  }
});

test("large", () => {
  // 100 cuts next to the far end: every cut but the first is on a short piece.
  const near = within(2000, () => minCost(1000000, range(100, 1)));
  const inner = minCost(101, range(100, 1));
  ok(near >= 1000000 && near <= 1000000 + inner, near);
  equal(minCost(128, range(100, 1).filter((i) => i % 2 === 0)) > 0, true);
  equal(minCost(64, range(63, 1)), 64 * 6);
});
