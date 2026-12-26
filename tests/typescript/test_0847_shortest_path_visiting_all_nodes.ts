import test from "node:test";

import { Random, equal, permutations, range, within } from "./helpers.js";
import { shortestPathLength } from "./solution.js";

test("examples", () => {
  equal(shortestPathLength([[1, 2, 3], [0], [0], [0]]), 4);
  equal(shortestPathLength([[1], [0, 2, 4], [1, 3, 4], [2], [1, 2]]), 4);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const n = r.int(1, 6);
    const distance = range(n).map((i) => range(n).map((j) => (i === j ? 0 : Infinity)));
    const add = (a: number, b: number): void => void (distance[a][b] = distance[b][a] = 1);
    for (let i = 1; i < n; i++) add(i, r.int(0, i - 1));
    for (let i = r.int(0, n); i > 0 && n > 1; i--) {
      const [a, b] = r.shuffle(range(n));
      add(a, b);
    }
    const graph = distance.map((row) => range(n).filter((j) => row[j] === 1));
    for (const k of range(n)) for (const i of range(n)) for (const j of range(n)) {
      distance[i][j] = Math.min(distance[i][j], distance[i][k] + distance[k][j]);
    }
    let best = Infinity;
    for (const order of permutations(range(n))) {
      best = Math.min(best, order.reduce((sum, node, i) => sum + (i ? distance[order[i - 1]][node] : 0), 0));
    }
    equal(shortestPathLength(graph), best, graph);
  }
});

test("large", () => {
  const star = range(12).map((i) => (i ? [0] : range(11, 1)));
  equal(within(2000, () => shortestPathLength(star)), 20);
  const complete = range(12).map((i) => range(12).filter((j) => i !== j));
  equal(within(2000, () => shortestPathLength(complete)), 11);
});
