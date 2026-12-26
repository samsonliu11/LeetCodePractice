import test from "node:test";

import { Random, equal, range, tuples, within } from "./helpers.js";
import { tallestBillboard } from "./solution.js";

test("examples", () => {
  equal(tallestBillboard([1, 2, 3, 6]), 6);
  equal(tallestBillboard([1, 2, 3, 4, 5, 6]), 10);
  equal(tallestBillboard([1, 2]), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const rods = r.ints(r.int(1, 7), 1, r.pick([5, 20, 1000]));
    let best = 0;
    for (const sides of tuples([-1, 0, 1], rods.length)) {
      if (sides.reduce((sum, side, i) => sum + side * rods[i], 0) !== 0) continue;
      best = Math.max(best, sides.reduce((sum, side, i) => sum + (side > 0 ? rods[i] : 0), 0));
    }
    equal(tallestBillboard(rods), best, rods);
  }
});

test("large", () => {
  equal(within(2000, () => tallestBillboard(Array(20).fill(250))), 2500);
  equal(within(2000, () => tallestBillboard(range(20, 230))), 2395);
});
