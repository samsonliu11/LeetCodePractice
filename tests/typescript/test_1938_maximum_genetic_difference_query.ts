import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { maxGeneticDifference } from "./solution.js";

test("examples", () => {
  equal(maxGeneticDifference([-1, 0, 1, 1], [[0, 2], [3, 2], [2, 5]]), [2, 3, 7]);
  equal(maxGeneticDifference([3, 7, -1, 2, 0, 7, 0, 2], [[4, 6], [1, 15], [0, 5]]), [6, 14, 7]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(2, 14);
    const relabel = r.shuffle(range(n));
    const parents = Array<number>(n).fill(-1);
    r.parents(n, r.int(1, n)).forEach((p, v) => (parents[relabel[v]] = p < 0 ? -1 : relabel[p]));
    const queries = range(r.int(1, 8)).map(() => [r.int(0, n - 1), r.pick([r.int(0, 20), 200000, r.int(0, 200000)])]);
    const expected = queries.map(([node, value]) => {
      let best = 0;
      for (let v = node; v >= 0; v = parents[v]) best = Math.max(best, v ^ value);
      return best;
    });
    equal(maxGeneticDifference(parents, queries), expected, [parents, queries]);
  }
});

test("large", () => {
  const n = 100000;
  const queries = range(30000).map((i) => [n - 1 - i, (i * 7919) % 200001]);
  const answer = within(2000, () => maxGeneticDifference(range(n, -1), queries));
  for (let i = 0; i < 30000; i += 3001) {
    equal(answer[i], range(n - i).reduce((best, v) => Math.max(best, v ^ queries[i][1]), 0));
  }
});
