import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { sumOfDistancesInTree } from "./solution.js";

test("examples", () => {
  equal(sumOfDistancesInTree(6, [[0, 1], [0, 2], [2, 3], [2, 4], [2, 5]]), [8, 12, 6, 10, 10, 10]);
  equal(sumOfDistancesInTree(1, []), [0]);
  equal(sumOfDistancesInTree(2, [[1, 0]]), [1, 1]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const n = r.int(1, 12);
    const edges = r.tree(n, r.int(1, n));
    const distance = range(n).map((i) => range(n).map((j) => (i === j ? 0 : Infinity)));
    for (const [a, b] of edges) distance[a][b] = distance[b][a] = 1;
    for (let k = 0; k < n; k++) for (const row of distance) for (let j = 0; j < n; j++) row[j] = Math.min(row[j], row[k] + distance[k][j]);
    equal(sumOfDistancesInTree(n, edges), distance.map((row) => row.reduce((a, b) => a + b, 0)), edges);
  }
});

test("large", () => {
  const n = 30000;
  const answer = within(2000, () => sumOfDistancesInTree(n, range(n - 1).map((v) => [v + 1, v])));
  equal([answer[0], answer[n - 1]], [(n * (n - 1)) / 2, (n * (n - 1)) / 2]);
  equal(sumOfDistancesInTree(n, range(n - 1).map((v) => [0, v + 1]))[7], 1 + 2 * (n - 2));
});
