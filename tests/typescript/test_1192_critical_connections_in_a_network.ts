import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { criticalConnections } from "./solution.js";

function brute(n: number, connections: number[][]): number[][] {
  return connections.filter((removed) => {
    const seen = new Set([0]);
    for (const v of seen) {
      for (const edge of connections) if (edge !== removed && edge.includes(v)) seen.add(edge[0] + edge[1] - v);
    }
    return seen.size < n;
  });
}

test("examples", () => {
  equal(sorted(criticalConnections(4, [[0, 1], [1, 2], [2, 0], [1, 3]])), sorted([[1, 3]]));
  equal(sorted(criticalConnections(2, [[0, 1]])), sorted([[0, 1]]));
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(2, 9);
    const edges = new Map(r.tree(n).map((edge) => [`${Math.min(...edge)},${Math.max(...edge)}`, edge as number[]]));
    for (let extra = r.int(0, 5); extra > 0; extra--) {
      const [a, b] = [r.int(0, n - 1), r.int(0, n - 1)];
      const key = `${Math.min(a, b)},${Math.max(a, b)}`;
      if (a !== b && !edges.has(key)) edges.set(key, [a, b]);
    }
    const connections = [...edges.values()];
    equal(sorted(criticalConnections(n, connections)), sorted(brute(n, connections)), connections);
  }
});

test("large", () => {
  const path = range(99999).map((v) => [v, v + 1]);
  equal(within(2000, () => criticalConnections(100000, path)).length, 99999);
  equal(within(2000, () => criticalConnections(100000, [...path, [99999, 0]])), []);
  equal(within(2000, () => criticalConnections(100000, [...path, [50000, 0]])).length, 49999);
});
