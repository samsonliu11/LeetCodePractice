import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { largestRectangleArea } from "./solution.js";

test("examples", () => {
  equal(largestRectangleArea([2, 1, 5, 6, 2, 3]), 10);
  equal(largestRectangleArea([2, 4]), 4);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const heights = r.ints(r.int(1, 12), 0, r.pick([2, 5, 10000]));
    let best = 0;
    for (let i = 0; i < heights.length; i++) {
      for (let j = i; j < heights.length; j++) best = Math.max(best, (j - i + 1) * Math.min(...heights.slice(i, j + 1)));
    }
    equal(largestRectangleArea(heights), best, heights);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => largestRectangleArea(Array(n).fill(10000))), 1e9);
  equal(within(2000, () => largestRectangleArea(range(n).map((i) => Math.floor(i / 10)))), 250000000);
  equal(within(2000, () => largestRectangleArea(range(n).map((i) => Math.floor((n - 1 - i) / 10)))), 250000000);
});
