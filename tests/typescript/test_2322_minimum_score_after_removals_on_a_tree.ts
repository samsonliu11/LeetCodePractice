import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { minimumScore } from "./solution.js";

function brute(nums: number[], edges: number[][]): number {
  let best = Infinity;
  edges.forEach((first, i) => edges.slice(i + 1).forEach((second) => {
    const label = range(nums.length);
    for (let round = 0; round < nums.length; round++) {
      for (const edge of edges) {
        if (edge !== first && edge !== second) label[edge[0]] = label[edge[1]] = Math.min(label[edge[0]], label[edge[1]]);
      }
    }
    const totals = [...new Set(label)].map((id) => nums.reduce((x, value, v) => (label[v] === id ? x ^ value : x), 0));
    best = Math.min(best, Math.max(...totals) - Math.min(...totals));
  }));
  return best;
}

test("examples", () => {
  equal(minimumScore([1, 5, 5, 4, 11], [[0, 1], [1, 2], [1, 3], [3, 4]]), 9);
  equal(minimumScore([5, 5, 2, 4, 4, 2], [[0, 1], [1, 2], [5, 2], [4, 3], [1, 3]]), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const n = r.int(3, 9);
    const nums = r.ints(n, 1, r.pick([7, 100, 1e8]));
    const edges = r.tree(n, r.int(1, n));
    equal(minimumScore(nums, edges), brute(nums, edges), [nums, edges]);
  }
});

test("large", () => {
  const r = new Random(1);
  const path = range(999).map((v) => [v, v + 1]);
  equal(within(2000, () => minimumScore(Array(1000).fill(1e8), path)), 0);
  ok(within(2000, () => minimumScore(r.ints(1000, 1, 1e8), r.tree(1000))) < 1e6);
});
