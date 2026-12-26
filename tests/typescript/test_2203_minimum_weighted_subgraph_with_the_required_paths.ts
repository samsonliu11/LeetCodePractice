import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { minimumWeight } from "./solution.js";

function brute(n: number, edges: number[][], src1: number, src2: number, dest: number): number {
  let best = Infinity;
  for (let mask = 1; mask < 1 << edges.length; mask++) {
    const kept = edges.filter((_, i) => (mask >> i) & 1);
    const weight = kept.reduce((total, edge) => total + edge[2], 0);
    if (weight >= best) continue;
    const reaches = (source: number): boolean => {
      const seen = new Set([source]);
      for (const v of seen) for (const [a, b] of kept) if (a === v) seen.add(b);
      return seen.has(dest);
    };
    if (reaches(src1) && reaches(src2)) best = weight;
  }
  ok(n >= 3);
  return best === Infinity ? -1 : best;
}

test("examples", () => {
  equal(minimumWeight(6, [[0, 2, 2], [0, 5, 6], [1, 0, 3], [1, 4, 5], [2, 1, 1], [2, 3, 3], [2, 3, 4], [3, 4, 2], [4, 5, 1]], 0, 1, 5), 9);
  equal(minimumWeight(3, [[0, 1, 1], [2, 1, 1]], 0, 1, 2), -1);
});

test("random against every edge subset", () => {
  const r = new Random();
  let solvable = 0;
  for (let round = 0; round < 600; round++) {
    const n = r.int(3, 6);
    const edges = range(r.int(0, 10)).map(() => [...r.shuffle(range(n)).slice(0, 2), r.int(1, 9)]);
    const [a, b, c] = r.shuffle(range(n));
    const expected = brute(n, edges, a, b, c);
    if (expected > 0) solvable++;
    equal(minimumWeight(n, edges, a, b, c), expected, [n, edges, a, b, c]);
  }
  ok(solvable > 100, solvable);
});

test("large", () => {
  const n = 100000;
  const path = range(n - 1).map((v) => [v, v + 1, 100000]);
  // The total exceeds 2^32.
  equal(within(2000, () => minimumWeight(n, path, 0, 1, n - 1)), (n - 1) * 100000);
  equal(within(2000, () => minimumWeight(n, path, 0, n - 1, 1)), -1);
});
