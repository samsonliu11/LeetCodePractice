import test from "node:test";

import { Random, equal, treeValues, within } from "./helpers.js";
import { recoverFromPreorder } from "./solution.js";

function write(node: TreeNode | null, depth = 0): string {
  return node ? "-".repeat(depth) + node.val + write(node.left, depth + 1) + write(node.right, depth + 1) : "";
}

function leftFirst(node: TreeNode | null): TreeNode | null {
  if (!node) return null;
  if (!node.left) [node.left, node.right] = [node.right, null];
  leftFirst(node.left);
  leftFirst(node.right);
  return node;
}

test("examples", () => {
  equal(treeValues(recoverFromPreorder("1-2--3--4-5--6--7")), [1, 2, 5, 3, 4, 6, 7]);
  equal(treeValues(recoverFromPreorder("1-2--3---4-5--6---7")), [1, 2, 5, 3, null, 6, null, 4, null, 7]);
  equal(treeValues(recoverFromPreorder("1-401--349---90--88")), [1, 401, null, 349, 88, 90]);
});

test("random round trips", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const root = leftFirst(r.binaryTree(r.int(1, 20), () => r.pick([1, 9, 10, 1e9, r.int(1, 1e9)])));
    equal(treeValues(recoverFromPreorder(write(root))), treeValues(root));
  }
});

test("chain of 1000 nodes", () => {
  let root = new TreeNode(1);
  for (let i = 1; i < 1000; i++) root = new TreeNode(i, root);
  const text = write(root);
  equal(treeValues(within(200, () => recoverFromPreorder(text))), treeValues(root));
});
