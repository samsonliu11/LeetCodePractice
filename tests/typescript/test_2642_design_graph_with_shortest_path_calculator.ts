import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { Graph } from "./solution.js";

test("examples", () => {
  const target = new Graph(4, [[0, 2, 5], [0, 1, 2], [1, 2, 1], [3, 0, 3]]);
  equal(target.shortestPath(3, 2), 6);
  equal(target.shortestPath(0, 3), -1);
  target.addEdge([1, 3, 4]);
  equal(target.shortestPath(0, 3), 6);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 300; round++) {
    const n = r.int(1, 7);
    const pairs = r.shuffle(range(n * n).filter((x) => x % n !== Math.floor(x / n)));
    const edges = pairs.map((x) => [Math.floor(x / n), x % n, r.int(1, 20)]);
    const present = edges.splice(0, r.int(0, edges.length));
    const graph = new Graph(n, present);
    for (let step = 0; step < 12; step++) {
      const added = r.bool(0.4) ? edges.pop() : undefined;
      if (added) {
        graph.addEdge(added);
        present.push(added);
      }
      const [a, b] = [r.int(0, n - 1), r.int(0, n - 1)];
      const distance = range(n).map((v) => (v === a ? 0 : Infinity));
      for (let k = 0; k < n; k++) for (const [u, v, w] of present) distance[v] = Math.min(distance[v], distance[u] + w);
      equal(graph.shortestPath(a, b), distance[b] === Infinity ? -1 : distance[b], [present, a, b]);
    }
  }
});

test("large", () => {
  const edges = range(10000).filter((x) => x % 100 !== Math.floor(x / 100)).map((x) =>
    [Math.floor(x / 100), x % 100, x % 100 === Math.floor(x / 100) + 1 ? 1 : 1e6]);
  within(2000, () => {
    const graph = new Graph(100, edges);
    for (let i = 0; i < 100; i++) equal(graph.shortestPath(0, 99), 99);
  });
});
