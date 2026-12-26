import test from "node:test";

import { equal, tuples, within } from "./helpers.js";
import { getMaxGridHappiness } from "./solution.js";

function brute(m: number, n: number, introverts: number, extroverts: number): number {
  let best = 0;
  for (const cells of tuples([0, 1, 2], m * n)) {
    if (cells.filter((c) => c === 1).length > introverts || cells.filter((c) => c === 2).length > extroverts) continue;
    let total = 0;
    cells.forEach((kind, at) => {
      if (kind === 0) return;
      const [i, j] = [Math.floor(at / n), at % n];
      const near = [[i - 1, j], [i + 1, j], [i, j - 1], [i, j + 1]];
      const count = near.filter(([a, b]) => a >= 0 && a < m && b >= 0 && b < n && cells[a * n + b] !== 0).length;
      total += kind === 1 ? 120 - 30 * count : 40 + 20 * count;
    });
    best = Math.max(best, total);
  }
  return best;
}

test("examples", () => {
  equal(getMaxGridHappiness(2, 3, 1, 2), 240);
  equal(getMaxGridHappiness(3, 1, 2, 1), 260);
  equal(getMaxGridHappiness(2, 2, 4, 0), 240);
});

test("small grids", () => {
  for (const [m, n] of [[1, 1], [1, 4], [2, 2], [2, 3], [3, 2], [5, 1], [2, 4]]) {
    for (let i = 0; i <= Math.min(m * n, 6); i += m * n > 6 ? 2 : 1) {
      for (let e = 0; e <= Math.min(m * n, 6); e += m * n > 6 ? 2 : 1) {
        equal(getMaxGridHappiness(m, n, i, e), brute(m, n, i, e), [m, n, i, e]);
      }
    }
  }
});

test("large", () => {
  equal(within(2000, () => getMaxGridHappiness(5, 5, 6, 0)), 720);
  // Six extroverts in a 2 x 3 block have seven neighbouring pairs.
  equal(within(2000, () => getMaxGridHappiness(5, 5, 0, 6)), 240 + 7 * 40);
  equal(within(2000, () => getMaxGridHappiness(5, 5, 6, 6)), 1240);
});
