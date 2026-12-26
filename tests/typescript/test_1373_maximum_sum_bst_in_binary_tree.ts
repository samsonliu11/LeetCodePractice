import test from "node:test";

import { Random, equal, tree, treeValues, within } from "./helpers.js";
import { maxSumBST } from "./solution.js";

function brute(root: TreeNode | null): number {
  const values = (node: TreeNode | null): number[] => (node ? [...values(node.left), node.val, ...values(node.right)] : []);
  const visit = (node: TreeNode | null): number => {
    if (!node) return 0;
    const all = values(node);
    const own = all.every((value, i) => i === 0 || all[i - 1] < value) ? all.reduce((a, b) => a + b, 0) : 0;
    return Math.max(own, visit(node.left), visit(node.right));
  };
  return visit(root);
}

test("examples", () => {
  equal(maxSumBST(tree([1, 4, 3, 2, 4, 2, 5, null, null, null, null, null, null, 4, 6])), 20);
  equal(maxSumBST(tree([4, 3, null, 1, 2])), 2);
  equal(maxSumBST(tree([-4, -2, -5])), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const root = r.binaryTree(r.int(1, 12), () => r.int(-6, 12));
    // Relabelling some trees in order produces large search trees.
    let next = r.int(-5, 3);
    const relabel = (node: TreeNode | null): void => {
      if (!node) return;
      relabel(node.left);
      node.val = r.bool(0.05) ? node.val : next++;
      relabel(node.right);
    };
    if (r.bool()) relabel(root);
    equal(maxSumBST(root), brute(root), treeValues(root));
  }
});

test("chain of 40000 nodes", () => {
  let root = new TreeNode(1);
  for (let value = 2; value <= 40000; value++) root = new TreeNode(value, root);
  equal(within(2000, () => maxSumBST(root)), (40000 * 40001) / 2);
});
