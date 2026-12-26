import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { largestPathValue } from "./solution.js";

function brute(colors: string, edges: number[][]): number {
  let best = 0;
  let cyclic = false;
  const walk = (path: number[]): void => {
    if (cyclic) return;
    for (const c of colors) best = Math.max(best, path.filter((v) => colors[v] === c).length);
    for (const [a, b] of edges) {
      if (a !== path[path.length - 1]) continue;
      if (path.includes(b)) cyclic = true;
      else walk([...path, b]);
    }
  };
  range(colors.length).forEach((v) => walk([v]));
  return cyclic ? -1 : best;
}

test("examples", () => {
  equal(largestPathValue("abaca", [[0, 1], [0, 2], [2, 3], [3, 4]]), 3);
  equal(largestPathValue("a", [[0, 0]]), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 7);
    const colors = r.string("abc", n);
    const rank = r.shuffle(range(n));
    const edges = range(r.int(0, 9)).map(() => [r.int(0, n - 1), r.int(0, n - 1)])
      .filter(([a, b]) => rank[a] < rank[b] || r.bool(0.05));
    equal(largestPathValue(colors, edges), brute(colors, edges), [colors, edges]);
  }
});

test("large", () => {
  const path = range(99999).map((v) => [v, v + 1]);
  equal(within(2000, () => largestPathValue("z".repeat(100000), path)), 100000);
  equal(within(2000, () => largestPathValue("z".repeat(100000), [...path, [99999, 0]])), -1);
});
