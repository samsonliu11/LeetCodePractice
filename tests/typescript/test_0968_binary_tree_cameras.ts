import test from "node:test";

import { Random, equal, tree, treeValues } from "./helpers.js";
import { minCameraCover } from "./solution.js";

function brute(root: TreeNode | null): number {
  const watch: number[] = [];
  const number = (node: TreeNode | null, parent: number): void => {
    if (!node) return;
    const id = watch.length;
    watch.push(1 << id);
    if (parent >= 0) {
      watch[id] |= 1 << parent;
      watch[parent] |= 1 << id;
    }
    number(node.left, id);
    number(node.right, id);
  };
  number(root, -1);
  let best = Infinity;
  for (let mask = 1; mask < 1 << watch.length; mask++) {
    const cameras = mask.toString(2).replace(/0/g, "").length;
    if (cameras < best && watch.every((near) => near & mask)) best = cameras;
  }
  return best;
}

test("examples", () => {
  equal(minCameraCover(tree([0, 0, null, 0, 0])), 1);
  equal(minCameraCover(tree([0, 0, null, 0, null, 0, null, null, 0])), 2);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const root = r.binaryTree(r.int(1, 10), () => 0);
    equal(minCameraCover(root), brute(root), treeValues(root));
  }
});

test("chains", () => {
  let root = new TreeNode(0);
  for (let n = 1; n <= 1000; n++) {
    equal(minCameraCover(root), Math.ceil(n / 3));
    root = new TreeNode(0, root);
  }
});
