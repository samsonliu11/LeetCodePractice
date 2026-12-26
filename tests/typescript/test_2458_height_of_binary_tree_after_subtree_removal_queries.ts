import test from "node:test";

import { Random, equal, range, tree, treeValues, within } from "./helpers.js";
import { treeQueries } from "./solution.js";

test("examples", () => {
  equal(treeQueries(tree([1, 3, 4, 2, null, 6, 5, null, null, null, null, null, 7]), [4]), [2]);
  equal(treeQueries(tree([5, 8, 9, 2, 1, 3, 7, 4, 6]), [3, 2, 4, 8]), [3, 2, 3, 2]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(2, 14);
    const labels = r.shuffle(range(n, 1));
    const root = r.binaryTree(n, () => labels.pop() ?? 0);
    const queries = r.shuffle(range(n, 1).filter((value) => value !== root?.val));
    const height = (node: TreeNode | null, cut: number): number =>
      node && node.val !== cut ? 1 + Math.max(height(node.left, cut), height(node.right, cut)) : -1;
    equal(treeQueries(root, queries), queries.map((value) => height(root, value)), [treeValues(root), queries]);
  }
});

test("chain of 100000 nodes", () => {
  const n = 100000;
  let root = new TreeNode(n);
  for (let value = n - 1; value > 0; value--) root = new TreeNode(value, root);
  const queries = range(10000, 2);
  equal(within(2000, () => treeQueries(root, queries)), queries.map((value) => value - 2));
});
