import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minEdgeReversals } from "./solution.js";

test("examples", () => {
  equal(minEdgeReversals(4, [[2, 0], [2, 1], [1, 3]]), [1, 1, 0, 2]);
  equal(minEdgeReversals(3, [[1, 2], [2, 0]]), [2, 0, 1]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(2, 12);
    const edges = r.tree(n, r.int(1, n));
    const cost = (v: number, from: number): number => edges.reduce((total, [a, b]) =>
      a === v && b !== from ? total + cost(b, v) : b === v && a !== from ? total + 1 + cost(a, v) : total, 0);
    equal(minEdgeReversals(n, edges), range(n).map((v) => cost(v, -1)), edges);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => minEdgeReversals(n, range(n - 1).map((v) => [v, v + 1]))), range(n));
});
