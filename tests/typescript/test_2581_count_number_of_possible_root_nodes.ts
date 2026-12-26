import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { rootCount } from "./solution.js";

test("examples", () => {
  equal(rootCount([[0, 1], [1, 2], [1, 3], [4, 2]], [[1, 3], [0, 1], [1, 0], [2, 4]], 3), 3);
  equal(rootCount([[0, 1], [1, 2], [2, 3], [3, 4]], [[1, 0], [3, 4], [2, 1], [3, 2]], 1), 5);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(2, 10);
    const edges = r.tree(n, r.int(1, n));
    const guesses = r.shuffle(edges.flatMap(([a, b]) => [[a, b], [b, a]])).slice(0, r.int(1, 2 * n - 2));
    const k = r.int(0, guesses.length);
    const roots = range(n).filter((root) => {
      const parent = new Map([[root, -1]]);
      for (const [v] of parent) for (const [a, b] of edges) if ((a === v || b === v) && !parent.has(a + b - v)) parent.set(a + b - v, v);
      return guesses.filter(([u, v]) => parent.get(v) === u).length >= k;
    });
    equal(rootCount(edges, guesses, k), roots.length, [edges, guesses, k]);
  }
});

test("large", () => {
  const n = 100000;
  const path = range(n - 1).map((v) => [v, v + 1]);
  equal(within(2000, () => rootCount(path, path, 50000)), 50000);
  equal(within(2000, () => rootCount(path, path, 0)), n);
});
