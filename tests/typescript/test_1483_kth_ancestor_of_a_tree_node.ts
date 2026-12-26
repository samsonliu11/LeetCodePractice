import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { TreeAncestor } from "./solution.js";

test("examples", () => {
  const target = new TreeAncestor(7, [-1, 0, 0, 1, 1, 2, 2]);
  equal(target.getKthAncestor(3, 1), 1);
  equal(target.getKthAncestor(5, 2), 0);
  equal(target.getKthAncestor(6, 3), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const n = r.int(1, 20);
    const parent = r.parents(n, r.int(1, n));
    const tree = new TreeAncestor(n, parent);
    for (let node = 0; node < n; node++) {
      let expected = node;
      for (let k = 1; k <= n; k++) {
        expected = expected < 0 ? -1 : parent[expected];
        equal(tree.getKthAncestor(node, k), expected, [parent, node, k]);
      }
    }
  }
});

test("large", () => {
  const n = 50000;
  within(2000, () => {
    const tree = new TreeAncestor(n, range(n, -1));
    let mismatches = 0;
    for (let k = 1; k <= n; k++) if (tree.getKthAncestor(n - 1, k) !== n - 1 - k) mismatches++;
    equal(mismatches, 0);
  });
});
