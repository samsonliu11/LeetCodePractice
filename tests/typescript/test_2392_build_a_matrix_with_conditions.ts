import test from "node:test";

import { Random, equal, ok, range, sorted, within } from "./helpers.js";
import { buildMatrix } from "./solution.js";

function check(k: number, rows: number[][], columns: number[][], matrix: number[][]): void {
  equal([matrix.length, ...matrix.map((row) => row.length)], Array(k + 1).fill(k));
  equal(sorted(matrix.flat().filter(Boolean)), range(k, 1));
  const at = (value: number): number => matrix.flat().indexOf(value);
  for (const [a, b] of rows) ok(Math.floor(at(a) / k) < Math.floor(at(b) / k), [rows, matrix]);
  for (const [a, b] of columns) ok(at(a) % k < at(b) % k, [columns, matrix]);
}

test("examples", () => {
  check(3, [[1, 2], [3, 2]], [[2, 1], [3, 2]], buildMatrix(3, [[1, 2], [3, 2]], [[2, 1], [3, 2]]));
  equal(buildMatrix(3, [[1, 2], [2, 3], [3, 1], [2, 3]], [[2, 1]]), []);
});

test("random", () => {
  const r = new Random();
  let impossible = 0;
  for (let round = 0; round < 1500; round++) {
    const k = r.int(2, 6);
    const conditions = (): number[][] => range(r.int(1, 5)).map(() => r.shuffle(range(k, 1)).slice(0, 2));
    const [rows, columns] = [conditions(), conditions()];
    const matrix = buildMatrix(k, rows, columns);
    if (matrix.length) {
      check(k, rows, columns, matrix);
      continue;
    }
    impossible++;
    const cyclic = [rows, columns].some((pairs) => range(k, 1).some((source) => {
      const seen = new Set(pairs.filter(([a]) => a === source).map(([, b]) => b));
      for (const v of seen) for (const [a, b] of pairs) if (a === v) seen.add(b);
      return seen.has(source);
    }));
    ok(cyclic, [rows, columns]);
  }
  ok(impossible > 100 && impossible < 1400, impossible);
});

test("large", () => {
  const chain = range(399, 1).map((v) => [v, v + 1]);
  const matrix = within(2000, () => buildMatrix(400, chain, chain));
  ok(matrix.every((row, i) => row[i] === i + 1));
});
