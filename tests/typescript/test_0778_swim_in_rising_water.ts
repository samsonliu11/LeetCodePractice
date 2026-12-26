import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { swimInWater } from "./solution.js";

function brute(grid: number[][]): number {
  const n = grid.length;
  for (let time = 0; ; time++) {
    const seen = new Set(grid[0][0] <= time ? [0] : []);
    for (const cell of seen) {
      const [i, j] = [Math.floor(cell / n), cell % n];
      for (const [a, b] of [[i + 1, j], [i - 1, j], [i, j + 1], [i, j - 1]]) if (grid[a]?.[b] <= time) seen.add(a * n + b);
    }
    if (seen.has(n * n - 1)) return time;
  }
}

test("examples", () => {
  equal(swimInWater([[0, 2], [1, 3]]), 3);
  equal(swimInWater([[0, 1, 2, 3, 4], [24, 23, 22, 21, 5], [12, 13, 14, 15, 16], [11, 17, 18, 19, 20], [10, 9, 8, 7, 6]]), 16);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 5);
    const heights = r.shuffle(range(n * n));
    const grid = range(n).map((i) => heights.slice(i * n, i * n + n));
    equal(swimInWater(grid), brute(grid), grid);
  }
});

test("large", () => {
  const snake = range(50).map((i) => range(50).map((j) => i * 50 + (i % 2 ? 49 - j : j)));
  equal(within(2000, () => swimInWater(snake)), snake[49][49]);
});
