import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { cherryPickup } from "./solution.js";

function brute(grid: number[][]): number {
  const n = grid.length;
  const paths: number[][] = [];
  const walk = (i: number, j: number, path: number[]): void => {
    if (i === n || j === n || grid[i][j] < 0) return;
    path = [...path, i * n + j];
    if (i === n - 1 && j === n - 1) paths.push(path);
    walk(i + 1, j, path);
    walk(i, j + 1, path);
  };
  walk(0, 0, []);
  let best = 0;
  for (const a of paths) {
    for (const b of paths) {
      best = Math.max(best, [...new Set([...a, ...b])].reduce((sum, cell) => sum + grid[Math.floor(cell / n)][cell % n], 0));
    }
  }
  return best;
}

test("examples", () => {
  equal(cherryPickup([[0, 1, -1], [1, 0, -1], [1, 1, 1]]), 5);
  equal(cherryPickup([[1, 1, -1], [1, -1, 1], [-1, 1, 1]]), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 800; round++) {
    const n = r.int(1, 4);
    const grid = range(n).map(() => range(n).map(() => r.pick([-1, 0, 0, 1, 1])));
    grid[0][0] = r.int(0, 1);
    grid[n - 1][n - 1] = r.int(0, 1);
    equal(cherryPickup(grid), brute(grid), grid);
  }
});

test("large", () => {
  const n = 50;
  equal(within(2000, () => cherryPickup(range(n).map(() => Array(n).fill(1)))), 4 * n - 4);
  equal(cherryPickup(range(n).map((i) => range(n).map((j) => (i + j === n ? -1 : 1)))), 0);
});
