import test from "node:test";

import { Random, equal, ok, range, tuples, within } from "./helpers.js";
import { modifiedGraphEdges } from "./solution.js";

function distance(n: number, edges: number[][], source: number, destination: number): number {
  const reached = range(n).map((v) => (v === source ? 0 : Infinity));
  for (let round = 0; round < n; round++) {
    for (const [a, b, w] of edges) {
      reached[a] = Math.min(reached[a], reached[b] + w);
      reached[b] = Math.min(reached[b], reached[a] + w);
    }
  }
  return reached[destination];
}

function check(n: number, edges: number[][], source: number, destination: number, target: number, possible: boolean): void {
  const result = modifiedGraphEdges(n, edges, source, destination, target);
  if (!possible) return equal(result, [], [n, edges, source, destination, target]);
  equal(result.length, edges.length, [n, edges, source, destination, target]);
  const key = ([a, b]: number[]): string => `${Math.min(a, b)},${Math.max(a, b)}`;
  const weights = new Map(result.map((edge) => [key(edge), edge[2]]));
  for (const edge of edges) {
    const w = weights.get(key(edge)) ?? 0;
    ok(edge[2] > 0 ? w === edge[2] : w >= 1 && w <= 2e9, [edges, result]);
  }
  equal(distance(n, result, source, destination), target, [n, edges, source, destination, target]);
}

test("examples", () => {
  check(5, [[4, 1, -1], [2, 0, -1], [0, 3, -1], [4, 3, -1]], 0, 1, 5, true);
  check(3, [[0, 1, -1], [0, 2, 5]], 0, 2, 6, false);
  check(4, [[1, 0, 4], [1, 2, 3], [2, 3, 5], [0, 3, -1]], 0, 2, 6, true);
});

test("random against every assignment", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const n = r.int(2, 5);
    const pairs = new Map(r.tree(n).map((edge) => [`${Math.min(...edge)},${Math.max(...edge)}`, edge as number[]]));
    for (let extra = r.int(0, 3); extra > 0; extra--) {
      const [a, b] = r.shuffle(range(n));
      const name = `${Math.min(a, b)},${Math.max(a, b)}`;
      if (!pairs.has(name)) pairs.set(name, [a, b]);
    }
    const edges = [...pairs.values()].map(([a, b], i) => [a, b, i < 4 && r.bool(0.6) ? -1 : r.int(1, 8)]);
    const [source, destination] = r.shuffle(range(n));
    const target = r.int(1, 9);
    const open = edges.filter((edge) => edge[2] < 0).length;
    let possible = false;
    for (const values of tuples(range(target + 1, 1), open)) {
      let used = 0;
      const filled = edges.map(([a, b, w]) => [a, b, w < 0 ? values[used++] : w]);
      if (distance(n, filled, source, destination) === target) {
        possible = true;
        break;
      }
    }
    check(n, edges, source, destination, target, possible);
  }
});

test("large", () => {
  const edges = range(100).flatMap((a) => range(99 - a, a + 1).map((b) => [a, b, -1]));
  within(2000, () => check(100, edges, 0, 99, 1e9, true));
  within(2000, () => check(100, edges.map(([a, b]) => [a, b, 1e7]), 0, 99, 1e9, false));
});
