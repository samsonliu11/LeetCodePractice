import test from "node:test";

import { Random, equal, tree, treeValues, within } from "./helpers.js";
import { maxPathSum } from "./solution.js";

function brute(root: TreeNode | null): number {
  let best = -Infinity;
  const down = (node: TreeNode | null): number[] =>
    node ? [node.val, ...[...down(node.left), ...down(node.right)].map((sum) => sum + node.val)] : [];
  const visit = (node: TreeNode | null): void => {
    if (!node) return;
    for (const a of [0, ...down(node.left)]) for (const b of [0, ...down(node.right)]) best = Math.max(best, a + b + node.val);
    visit(node.left);
    visit(node.right);
  };
  visit(root);
  return best;
}

test("examples", () => {
  equal(maxPathSum(tree([1, 2, 3])), 6);
  equal(maxPathSum(tree([-10, 9, 20, null, null, 15, 7])), 42);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const root = r.binaryTree(r.int(1, 12), () => r.int(-10, 6));
    equal(maxPathSum(root), brute(root), treeValues(root));
  }
});

test("chain of 30000 nodes", () => {
  let root = new TreeNode(1000);
  for (let i = 1; i < 30000; i++) root = i % 2 ? new TreeNode(1000, root) : new TreeNode(1000, null, root);
  equal(within(2000, () => maxPathSum(root)), 3e7);
  equal(maxPathSum(new TreeNode(-1000)), -1000);
});
