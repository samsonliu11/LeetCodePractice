import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { hitBricks } from "./solution.js";

function brute(input: number[][], hits: number[][]): number[] {
  const grid = input.map((row) => [...row]);
  return hits.map(([x, y]) => {
    if (!grid[x][y]) return 0;
    grid[x][y] = 0;
    const stable = new Set(range(grid[0].length).filter((j) => grid[0][j]).map((j) => `0,${j}`));
    for (const key of stable) {
      const [i, j] = key.split(",").map(Number);
      for (const [a, b] of [[i + 1, j], [i - 1, j], [i, j + 1], [i, j - 1]]) if (grid[a]?.[b]) stable.add(`${a},${b}`);
    }
    let fallen = 0;
    grid.forEach((row, i) => row.forEach((cell, j) => {
      if (cell && !stable.has(`${i},${j}`)) [row[j], fallen] = [0, fallen + 1];
    }));
    return fallen;
  });
}

test("examples", () => {
  equal(hitBricks([[1, 0, 0, 0], [1, 1, 1, 0]], [[1, 0]]), [2]);
  equal(hitBricks([[1, 0, 0, 0], [1, 1, 0, 0]], [[1, 1], [1, 0]]), [0, 0]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const [m, n] = [r.int(1, 5), r.int(1, 5)];
    const bricks = range(m).map(() => range(n).map(() => (r.bool(0.75) ? 1 : 0)));
    // The statement assumes stable bricks, so everything detached from the top is left out.
    const grid = bricks.map((row) => row.map(() => 0));
    for (let pass = 0; pass < m * n; pass++) {
      bricks.forEach((row, i) => row.forEach((brick, j) => {
        const held = i === 0 || [[i - 1, j], [i + 1, j], [i, j - 1], [i, j + 1]].some(([a, b]) => grid[a]?.[b]);
        if (brick && held) grid[i][j] = 1;
      }));
    }
    const cells = r.shuffle(range(m * n)).slice(0, r.int(1, m * n));
    const hits = cells.map((cell) => [Math.floor(cell / n), cell % n]);
    equal(hitBricks(grid, hits), brute(grid, hits), [grid, hits]);
  }
});

test("large", () => {
  const grid = range(200).map(() => Array<number>(200).fill(1));
  const hits = range(40000).map((cell) => [Math.floor(cell / 200), cell % 200]);
  const fallen = within(2000, () => hitBricks(grid, hits));
  equal(fallen.reduce((a, b) => a + b, 0), 199 * 200);
  equal(fallen[199], 199 * 200);
});
