import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { maxNumEdgesToRemove } from "./solution.js";

function connected(n: number, edges: number[][]): boolean {
  const seen = new Set([1]);
  for (const v of seen) for (const [, a, b] of edges) if (a === v || b === v) seen.add(a + b - v);
  return seen.size === n;
}

function brute(n: number, edges: number[][]): number {
  let best = -1;
  for (let mask = 0; mask < 1 << edges.length; mask++) {
    const kept = edges.filter((_, i) => (mask >> i) & 1);
    if (edges.length - kept.length <= best) continue;
    if ([1, 2].every((person) => connected(n, kept.filter(([type]) => type !== 3 - person)))) best = edges.length - kept.length;
  }
  return best;
}

test("examples", () => {
  equal(maxNumEdgesToRemove(4, [[3, 1, 2], [3, 2, 3], [1, 1, 3], [1, 2, 4], [1, 1, 2], [2, 3, 4]]), 2);
  equal(maxNumEdgesToRemove(4, [[3, 1, 2], [3, 2, 3], [1, 1, 4], [2, 1, 4]]), 0);
  equal(maxNumEdgesToRemove(4, [[3, 2, 3], [1, 1, 2], [2, 3, 4]]), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const n = r.int(1, 5);
    const all: number[][] = [];
    for (let u = 1; u <= n; u++) for (let v = u + 1; v <= n; v++) for (const type of [1, 2, 3]) all.push([type, u, v]);
    const edges = r.shuffle(all).slice(0, r.int(1, 9));
    if (edges.length) equal(maxNumEdgesToRemove(n, edges), brute(n, edges), [n, edges]);
  }
});

test("large", () => {
  const path = range(99999, 1).map((v) => [3, v, v + 1]);
  equal(within(2000, () => maxNumEdgesToRemove(100000, [...path, [1, 1, 100000]])), 1);
  equal(within(2000, () => maxNumEdgesToRemove(100000, path.slice(1))), -1);
});
