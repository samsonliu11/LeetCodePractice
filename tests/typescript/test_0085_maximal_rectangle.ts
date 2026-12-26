import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { maximalRectangle } from "./solution.js";

function brute(matrix: string[][]): number {
  let best = 0;
  for (let top = 0; top < matrix.length; top++) {
    for (let left = 0; left < matrix[0].length; left++) {
      let width = Infinity;
      for (let bottom = top; bottom < matrix.length; bottom++) {
        const row = matrix[bottom].slice(left).join("");
        width = Math.min(width, (row + "0").indexOf("0"));
        best = Math.max(best, width * (bottom - top + 1));
      }
    }
  }
  return best;
}

test("examples", () => {
  equal(maximalRectangle([["1", "0", "1", "0", "0"], ["1", "0", "1", "1", "1"], ["1", "1", "1", "1", "1"], ["1", "0", "0", "1", "0"]]), 6);
  equal(maximalRectangle([["0"]]), 0);
  equal(maximalRectangle([["1"]]), 1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const [m, n] = [r.int(1, 6), r.int(1, 6)];
    const matrix = range(m).map(() => range(n).map(() => (r.bool(0.7) ? "1" : "0")));
    equal(maximalRectangle(matrix), brute(matrix), matrix);
  }
});

test("large", () => {
  equal(within(2000, () => maximalRectangle(range(200).map(() => Array(200).fill("1")))), 40000);
  equal(within(2000, () => maximalRectangle(range(200).map((i) => range(200).map((j) => (i + j < 200 ? "1" : "0"))))), 10100);
});
