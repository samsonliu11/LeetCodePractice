import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { treeQueries } from "./solution.js";

test("examples", () => {
  equal(treeQueries(2, [[1, 2, 7]], [[2, 2], [1, 1, 2, 4], [2, 2]]), [7, 4]);
  equal(treeQueries(3, [[1, 2, 2], [1, 3, 4]], [[2, 1], [2, 3], [1, 1, 3, 7], [2, 2], [2, 3]]), [0, 4, 2, 7]);
  equal(treeQueries(4, [[1, 2, 2], [2, 3, 1], [3, 4, 5]], [[2, 4], [2, 3], [1, 2, 3, 3], [2, 2], [2, 3]]), [8, 3, 2, 5]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 10);
    const edges = r.tree(n, r.int(1, n)).map(([a, b]) => [a + 1, b + 1, r.int(1, 20)]);
    const queries = range(r.int(1, 15)).map(() => {
      if (n === 1 || r.bool()) return [2, r.int(1, n)];
      const [u, v] = r.shuffle(r.pick(edges).slice(0, 2));
      return [1, u, v, r.int(1, 20)];
    });
    const current = edges.map((edge) => [...edge]);
    const expected: number[] = [];
    for (const [type, u, v, w] of queries) {
      if (type === 1) {
        for (const edge of current) if (edge.includes(u) && edge[0] + edge[1] === u + v && (edge[0] === u || edge[1] === u)) edge[2] = w;
        continue;
      }
      const distance = new Map([[1, 0]]);
      for (const [node, d] of distance) {
        for (const [a, b, length] of current) {
          const next = a === node ? b : b === node ? a : 0;
          if (next && !distance.has(next)) distance.set(next, d + length);
        }
      }
      expected.push(distance.get(u) ?? -1);
    }
    equal(treeQueries(n, edges, queries), expected, [edges, queries]);
  }
});

test("large", () => {
  const n = 100000;
  const path = range(n - 1, 1).map((v) => [v, v + 1, 10000]);
  const queries = range(100000).map((i) => (i % 2 ? [2, n] : [1, 1 + i / 2, 2 + i / 2, 1]));
  const answer = within(2000, () => treeQueries(n, path, queries));
  equal(answer[answer.length - 1], (n - 1) * 10000 - 50000 * 9999);
});
