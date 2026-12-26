import test from "node:test";

import { Random, equal, range, tuples, within } from "./helpers.js";
import { maximumScore } from "./solution.js";

test("examples", () => {
  equal(maximumScore([[0, 0, 0, 0, 0], [0, 0, 3, 0, 0], [0, 1, 0, 0, 0], [5, 0, 0, 3, 0], [0, 0, 0, 0, 2]]), 11);
  equal(maximumScore([[10, 9, 0, 0, 15], [7, 1, 0, 8, 0], [5, 20, 0, 11, 0], [0, 0, 0, 1, 2], [8, 12, 1, 10, 3]]), 94);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const n = r.int(1, 4);
    const grid = range(n).map(() => r.ints(n, 0, r.pick([1, 9, 1000000000])));
    let best = 0;
    for (const heights of tuples(range(n + 1), n)) {
      let score = 0;
      for (let i = 0; i < n; i++) {
        for (let j = 0; j < n; j++) {
          if (i >= heights[j] && ((heights[j - 1] ?? 0) > i || (heights[j + 1] ?? 0) > i)) score += grid[i][j];
        }
      }
      best = Math.max(best, score);
    }
    equal(maximumScore(grid), best, grid);
  }
});

test("large", () => {
  // A black cell serves two neighbours, so each row needs at least 34 of them.
  equal(within(2000, () => maximumScore(range(100).map(() => Array(100).fill(1e9)))), 6600 * 1e9);
  equal(maximumScore([[7]]), 0);
});
