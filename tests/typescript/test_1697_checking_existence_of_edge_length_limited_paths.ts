import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { distanceLimitedPathsExist } from "./solution.js";

test("examples", () => {
  equal(distanceLimitedPathsExist(3, [[0, 1, 2], [1, 2, 4], [2, 0, 8], [1, 0, 16]], [[0, 1, 2], [0, 2, 5]]), [false, true]);
  equal(distanceLimitedPathsExist(5, [[0, 1, 10], [1, 2, 5], [2, 3, 9], [3, 4, 13]], [[0, 4, 14], [1, 4, 13]]), [true, false]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(2, 8);
    const pair = (): number[] => r.shuffle(range(n)).slice(0, 2);
    const edges = range(r.int(1, 12)).map(() => [...pair(), r.int(1, 9)]);
    const queries = range(r.int(1, 8)).map(() => [...pair(), r.int(1, 10)]);
    const expected = queries.map(([p, q, limit]) => {
      const seen = new Set([p]);
      for (const v of seen) for (const [a, b, d] of edges) if (d < limit && (a === v || b === v)) seen.add(a + b - v);
      return seen.has(q);
    });
    equal(distanceLimitedPathsExist(n, edges, queries), expected, [n, edges, queries]);
  }
});

test("large", () => {
  const path = range(99999).map((v) => [v, v + 1, v + 1]);
  const queries = range(100000).map((i) => [0, 99999, i + 1]);
  const answer = within(2000, () => distanceLimitedPathsExist(100000, path, queries));
  equal(answer.indexOf(true), 99999);
});
