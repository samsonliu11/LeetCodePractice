import test from "node:test";

import { Random, close, range, within } from "./helpers.js";
import { separateSquares } from "./solution.js";

test("examples", () => {
  close(separateSquares([[0, 0, 1], [2, 2, 1]]), 1.0);
  close(separateSquares([[0, 0, 2], [1, 1, 1]]), 1.0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const size = r.pick([5, 12]);
    const squares = range(r.int(1, 7)).map(() => [r.int(0, size), r.int(0, size), r.int(1, 5)]);
    const cells = new Set<number>();
    for (const [x, y, side] of squares) for (let i = x; i < x + side; i++) for (let j = y; j < y + side; j++) cells.add(100 * j + i);
    const rows = range(20).map((j) => [...cells].filter((cell) => Math.floor(cell / 100) === j).length);
    let left = cells.size / 2;
    let row = 0;
    while (left > rows[row]) left -= rows[row++];
    close(separateSquares(squares), row + left / rows[row], 1e-9, squares);
  }
});

test("large", () => {
  const n = 50000;
  // One tower of overlapping squares, with a wide gap up to an equal tower.
  const tower = range(n).map((i) => [(i % (n / 2)) % 7, i < n / 2 ? i : 900000000 + i, 100]);
  close(within(2000, () => separateSquares(tower)), n / 2 + 99, 1e-5);
  const apart = range(n).map((i) => [20000 * i, 20000 * (n - 1 - i), 10000]);
  close(within(2000, () => separateSquares(apart)), 20000 * (n / 2 - 1) + 10000, 1e-5);
  close(separateSquares([[0, 0, 30000000], [1e9, 1e9, 10000000]]), (9e14 + 1e14) / 2 / 3e7, 1e-5);
});
