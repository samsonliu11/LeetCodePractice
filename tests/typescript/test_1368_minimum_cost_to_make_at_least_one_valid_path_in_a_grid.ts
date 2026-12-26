import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minCost } from "./solution.js";

function brute(grid: number[][]): number {
  const [m, n] = [grid.length, grid[0].length];
  const cost = grid.map((row) => row.map(() => Infinity));
  cost[0][0] = 0;
  for (let round = 0; round < m * n; round++) {
    for (let i = 0; i < m; i++) {
      for (let j = 0; j < n; j++) {
        [[0, 1], [0, -1], [1, 0], [-1, 0]].forEach(([di, dj], k) => {
          if (cost[i + di]?.[j + dj] === undefined) return;
          cost[i + di][j + dj] = Math.min(cost[i + di][j + dj], cost[i][j] + (grid[i][j] === k + 1 ? 0 : 1));
        });
      }
    }
  }
  return cost[m - 1][n - 1];
}

test("examples", () => {
  equal(minCost([[1, 1, 1, 1], [2, 2, 2, 2], [1, 1, 1, 1], [2, 2, 2, 2]]), 3);
  equal(minCost([[1, 1, 3], [3, 2, 2], [1, 1, 4]]), 0);
  equal(minCost([[1, 2], [4, 3]]), 1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const n = r.int(1, 5);
    const grid = range(r.int(1, 5)).map(() => r.ints(n, 1, 4));
    equal(minCost(grid), brute(grid), grid);
  }
});

test("large", () => {
  const snake = range(100).map((i) => range(100).map((j) => (i % 2 ? (j ? 2 : 3) : j < 99 ? 1 : 3)));
  equal(within(2000, () => minCost(snake)), 0);
  equal(within(2000, () => minCost(range(100).map(() => Array<number>(100).fill(4)))), 198);
});
