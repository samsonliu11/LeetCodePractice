import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { findRedundantDirectedConnection } from "./solution.js";

function rootedTree(n: number, edges: number[][]): boolean {
  const roots = range(n, 1).filter((v) => !edges.some(([, child]) => child === v));
  if (roots.length !== 1) return false;
  const seen = new Set(roots);
  for (const v of seen) for (const [parent, child] of edges) if (parent === v) seen.add(child);
  return seen.size === n;
}

test("examples", () => {
  equal(findRedundantDirectedConnection([[1, 2], [1, 3], [2, 3]]), [2, 3]);
  equal(findRedundantDirectedConnection([[1, 2], [2, 3], [3, 4], [4, 1], [1, 5]]), [4, 1]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const n = r.int(3, 9);
    const label = r.shuffle(range(n, 1));
    const edges = range(n - 1, 1).map((i) => [label[r.int(0, i - 1)], label[i]]);
    for (;;) {
      const [a, b] = [r.int(1, n), r.int(1, n)];
      if (a === b || edges.some(([x, y]) => x === a && y === b)) continue;
      edges.push([a, b]);
      break;
    }
    r.shuffle(edges);
    const expected = edges.findLast((edge) => rootedTree(n, edges.filter((other) => other !== edge)));
    equal(findRedundantDirectedConnection(edges), expected, edges);
  }
});

test("large", () => {
  const path = range(999, 1).map((v) => [v, v + 1]);
  equal(within(2000, () => findRedundantDirectedConnection([...path, [1000, 1]])), [1000, 1]);
  equal(within(2000, () => findRedundantDirectedConnection([[1000, 500], ...path])), [1000, 500]);
});
