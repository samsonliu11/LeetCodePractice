import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { reachableNodes } from "./solution.js";

function brute(edges: number[][], maxMoves: number, n: number): number {
  const adjacent = new Map<string, string[]>();
  const connect = (a: string, b: string): void => {
    adjacent.set(a, [...(adjacent.get(a) ?? []), b]);
    adjacent.set(b, [...(adjacent.get(b) ?? []), a]);
  };
  for (const [u, v, inner] of edges) {
    const chain = [`${u}`, ...range(inner).map((i) => `${u}-${v}-${i}`), `${v}`];
    for (let i = 1; i < chain.length; i++) connect(chain[i - 1], chain[i]);
  }
  ok(n > 0);
  const depth = new Map([["0", 0]]);
  for (const [node, moves] of depth) {
    if (moves < maxMoves) for (const next of adjacent.get(node) ?? []) if (!depth.has(next)) depth.set(next, moves + 1);
  }
  return depth.size;
}

test("examples", () => {
  equal(reachableNodes([[0, 1, 10], [0, 2, 1], [1, 2, 2]], 6, 3), 13);
  equal(reachableNodes([[0, 1, 4], [1, 2, 6], [0, 2, 8], [1, 3, 1]], 10, 4), 23);
  equal(reachableNodes([[1, 2, 4], [1, 4, 5], [1, 3, 1], [2, 3, 4], [3, 4, 5]], 17, 5), 1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 6);
    const edges: number[][] = [];
    for (let u = 0; u < n; u++) for (let v = u + 1; v < n; v++) if (r.bool()) edges.push([u, v, r.int(0, 6)]);
    const moves = r.int(0, 20);
    equal(reachableNodes(edges, moves, n), brute(edges, moves, n), [edges, moves, n]);
  }
});

test("large", () => {
  const r = new Random(1);
  const edges = new Map<number, number[]>();
  for (let v = 1; v < 3000; v++) edges.set((v - 1) * 3000 + v, [v - 1, v, 10000]);
  while (edges.size < 10000) {
    const [u, v] = [r.int(0, 2998), r.int(1, 2999)];
    if (u < v) edges.set(u * 3000 + v, [u, v, 10000]);
  }
  equal(within(2000, () => reachableNodes([...edges.values()], 1e9, 3000)), 3000 + 10000 * 10000);
});
