import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { isPrintable } from "./solution.js";

// Undoes prints: a color whose bounding box holds only itself or cleared cells can be lifted.
function peel(input: number[][]): boolean {
  const grid = input.map((row) => [...row]);
  for (;;) {
    const colors = [...new Set(grid.flat())].filter((color) => color > 0);
    if (colors.length === 0) return true;
    const liftable = colors.find((color) => {
      const rows = range(grid.length).filter((i) => grid[i].includes(color));
      const columns = range(grid[0].length).filter((j) => grid.some((row) => row[j] === color));
      return grid.slice(rows[0], rows[rows.length - 1] + 1).every((row) =>
        row.slice(columns[0], columns[columns.length - 1] + 1).every((cell) => cell === color || cell === 0));
    });
    if (liftable === undefined) return false;
    grid.forEach((row) => row.forEach((cell, j) => (row[j] = cell === liftable ? 0 : cell)));
  }
}

test("examples", () => {
  equal(isPrintable([[1, 1, 1, 1], [1, 2, 2, 1], [1, 2, 2, 1], [1, 1, 1, 1]]), true);
  equal(isPrintable([[1, 1, 1, 1], [1, 1, 3, 3], [1, 1, 3, 4], [5, 5, 1, 4]]), true);
  equal(isPrintable([[1, 2, 1], [2, 1, 2], [1, 2, 1]]), false);
});

test("random", () => {
  const r = new Random();
  let printable = 0;
  for (let round = 0; round < 3000; round++) {
    const [m, n] = [r.int(1, 5), r.int(1, 5)];
    const grid = range(m).map(() => Array<number>(n).fill(1));
    for (let color = 2; color <= 5; color++) {
      const [a, b, c, d] = [r.int(0, m - 1), r.int(0, m - 1), r.int(0, n - 1), r.int(0, n - 1)];
      for (let i = Math.min(a, b); i <= Math.max(a, b); i++) for (let j = Math.min(c, d); j <= Math.max(c, d); j++) grid[i][j] = color;
    }
    if (r.bool()) grid[r.int(0, m - 1)][r.int(0, n - 1)] = r.int(1, 5);
    const expected = peel(grid);
    if (expected) printable++;
    equal(isPrintable(grid), expected, grid);
  }
  ok(printable > 500 && printable < 2990, printable);
});

test("large", () => {
  equal(within(2000, () => isPrintable(range(60).map((i) => range(60).map((j) => ((i + j) % 60) + 1)))), false);
  equal(within(2000, () => isPrintable(range(60).map((i) => range(60).map((j) => Math.min(i, j) + 1)))), true);
});
