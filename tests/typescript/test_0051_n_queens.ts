import test from "node:test";

import { equal, permutations, range, sorted, within } from "./helpers.js";
import { solveNQueens } from "./solution.js";

test("examples", () => {
  equal(sorted(solveNQueens(4)), sorted([[".Q..", "...Q", "Q...", "..Q."], ["..Q.", "Q...", "...Q", ".Q.."]]));
  equal(sorted(solveNQueens(1)), sorted([["Q"]]));
});

test("small boards", () => {
  for (let n = 1; n <= 7; n++) {
    const expected = [...permutations(range(n))]
      .filter((cols) => cols.every((a, i) => cols.every((b, j) => i === j || Math.abs(a - b) !== Math.abs(i - j))))
      .map((cols) => cols.map((col) => range(n).map((j) => (j === col ? "Q" : ".")).join("")));
    equal(sorted(solveNQueens(n)), sorted(expected), n);
  }
});

test("large", () => {
  equal(within(2000, () => solveNQueens(9)).length, 352);
});
