import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { longestPath } from "./solution.js";

test("examples", () => {
  equal(longestPath([-1, 0, 0, 1, 1, 2], "abacbe"), 3);
  equal(longestPath([-1, 0, 0, 0], "aabc"), 3);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 12);
    const parent = r.parents(n, r.int(1, n));
    const s = r.string("abc", n);
    const longest = (node: number, from: number): number => 1 + Math.max(0, ...range(n)
      .filter((v) => v !== from && s[v] !== s[node] && (parent[v] === node || parent[node] === v))
      .map((v) => longest(v, node)));
    equal(longestPath(parent, s), Math.max(...range(n).map((v) => longest(v, -1))), [parent, s]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => longestPath(range(n, -1), "ab".repeat(n / 2))), n);
  equal(within(2000, () => longestPath(range(n, -1), "a".repeat(n))), 1);
});
