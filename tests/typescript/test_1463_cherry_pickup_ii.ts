import test from "node:test";

import { Random, equal, range, tuples, within } from "./helpers.js";
import { cherryPickup } from "./solution.js";

function brute(grid: number[][]): number {
  const [rows, cols] = [grid.length, grid[0].length];
  const paths = (start: number): number[][] =>
    [...tuples([-1, 0, 1], rows - 1)]
      .map((steps) => steps.reduce((path, step) => [...path, path[path.length - 1] + step], [start]))
      .filter((path) => path.every((col) => col >= 0 && col < cols));
  let best = 0;
  for (const a of paths(0)) {
    for (const b of paths(cols - 1)) {
      best = Math.max(best, grid.reduce((sum, row, i) => sum + row[a[i]] + (a[i] === b[i] ? 0 : row[b[i]]), 0));
    }
  }
  return best;
}

test("examples", () => {
  equal(cherryPickup([[3, 1, 1], [2, 5, 1], [1, 5, 5], [2, 1, 1]]), 24);
  equal(cherryPickup([[1, 0, 0, 0, 0, 0, 1], [2, 0, 0, 0, 0, 3, 0], [2, 0, 9, 0, 0, 0, 0], [0, 3, 0, 5, 4, 0, 0], [1, 0, 2, 3, 0, 0, 6]]), 28);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 300; round++) {
    const [rows, cols] = [r.int(2, 5), r.int(2, 5)];
    const grid = range(rows).map(() => r.ints(cols, 0, r.pick([1, 9, 100])));
    equal(cherryPickup(grid), brute(grid), grid);
  }
});

test("large", () => {
  equal(within(2000, () => cherryPickup(range(70).map(() => Array(70).fill(100)))), 14000);
});
