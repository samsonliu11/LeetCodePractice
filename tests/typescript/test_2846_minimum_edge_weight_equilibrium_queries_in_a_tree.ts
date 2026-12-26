import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minOperationsQueries } from "./solution.js";

test("examples", () => {
  equal(minOperationsQueries(7, [[0, 1, 1], [1, 2, 1], [2, 3, 1], [3, 4, 2], [4, 5, 2], [5, 6, 2]], [[0, 3], [3, 6], [2, 6], [0, 6]]), [0, 0, 1, 3]);
  equal(minOperationsQueries(8, [[1, 2, 6], [1, 3, 4], [2, 4, 6], [2, 5, 3], [3, 6, 6], [3, 0, 8], [7, 0, 2]], [[4, 6], [0, 4], [6, 5], [7, 4]]), [1, 2, 2, 3]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 12);
    const edges = r.tree(n, r.int(1, n)).map((edge) => [...edge, r.pick([1, 2, 3, 26])]);
    const queries = range(r.int(1, 10)).map(() => [r.int(0, n - 1), r.int(0, n - 1)]);
    const path = (v: number, to: number, from: number): number[] | null => {
      if (v === to) return [];
      for (const [a, b, w] of edges) {
        const next = a === v ? b : b === v ? a : from;
        const rest = next === from ? null : path(next, to, v);
        if (rest) return [w, ...rest];
      }
      return null;
    };
    const expected = queries.map(([a, b]) => {
      const weights = path(a, b, -1) ?? [];
      return weights.length - Math.max(0, ...weights.map((w) => weights.filter((other) => other === w).length));
    });
    equal(minOperationsQueries(n, edges, queries), expected, [edges, queries]);
  }
});

test("large", () => {
  const n = 10000;
  const path = range(n - 1).map((v) => [v, v + 1, (v % 26) + 1]);
  const queries = range(20000).map((i) => [i % n, n - 1 - (i % n)]);
  equal(within(2000, () => minOperationsQueries(n, path, queries))[0], 9999 - 385);
  const r = new Random(1);
  equal(within(2000, () => minOperationsQueries(n, r.tree(n).map((edge) => [...edge, 7]), queries)), Array(20000).fill(0));
});
