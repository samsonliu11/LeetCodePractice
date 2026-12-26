import test from "node:test";

import { Random, equal, ok, range, tree, treeValues, within } from "./helpers.js";
import { canMerge } from "./solution.js";

type Values = (number | null)[];

// Tries every order of merges on level-order copies.
function brute(input: Values[]): Values {
  let answer: Values = [];
  const visit = (trees: Values[]): void => {
    if (answer.length) return;
    if (trees.length === 1) {
      const inorder = (node: TreeNode | null): number[] => (node ? [...inorder(node.left), node.val, ...inorder(node.right)] : []);
      const all = inorder(tree(trees[0]));
      if (all.every((value, i) => i === 0 || all[i - 1] < value)) answer = trees[0];
      return;
    }
    trees.forEach((_, i) => trees.forEach((_, j) => {
      if (i === j) return;
      const host = tree(trees[i]);
      const graft = tree(trees[j]);
      const attach = (node: TreeNode | null): boolean => {
        if (!node || !graft) return false;
        if (node.val === graft.val && !node.left && !node.right) {
          [node.left, node.right] = [graft.left, graft.right];
          return true;
        }
        return attach(node.left) || attach(node.right);
      };
      if (attach(host)) visit([...trees.filter((_, k) => k !== i && k !== j), treeValues(host)]);
    }));
  };
  visit(input);
  return answer;
}

test("examples", () => {
  equal(treeValues(canMerge([tree([2, 1]), tree([3, 2, 5]), tree([5, 4])])), [3, 2, 5, 1, null, 4]);
  equal(treeValues(canMerge([tree([5, 3, 8]), tree([3, 2, 6])])), []);
  equal(treeValues(canMerge([tree([5, 4]), tree([3])])), []);
});

test("random splits of search trees", () => {
  const r = new Random();
  let merged = 0;
  for (let round = 0; round < 1500; round++) {
    const labels = r.shuffle(range(r.int(3, 9), 1));
    let next = 1;
    const relabel = (node: TreeNode | null): void => {
      if (!node) return;
      relabel(node.left);
      node.val = r.bool(0.05) ? labels[0] : next++;
      relabel(node.right);
    };
    const whole = r.binaryTree(labels.length, () => 0);
    relabel(whole);
    const pieces: Values[] = [];
    const split = (node: TreeNode | null): void => {
      if (!node || (!node.left && !node.right)) return;
      pieces.push(treeValues(new TreeNode(node.val, node.left && new TreeNode(node.left.val), node.right && new TreeNode(node.right.val))));
      split(node.left);
      split(node.right);
    };
    split(whole);
    const ordered = pieces.every(([value, a, b]) => (a ?? 0) < (value ?? 0) && (b ?? 99) > (value ?? 0));
    if (!ordered || new Set(pieces.map(([value]) => value)).size < pieces.length || pieces.length > 5) continue;
    if (r.bool(0.1)) pieces.push([20]);
    r.shuffle(pieces);
    const expected = brute(pieces);
    if (expected.length) merged++;
    equal(treeValues(canMerge(pieces.map(tree))), expected, pieces);
  }
  ok(merged > 300, merged);
});

test("cycles and chains", () => {
  equal(canMerge([tree([1, null, 2]), tree([2, 1])]), null);
  const n = 49999;
  const chain = range(n, 1).map((value) => tree([value, null, value + 1]));
  let node = within(2000, () => canMerge(chain));
  let length = 0;
  for (; node; node = node.right) equal(node.val, ++length);
  equal(length, n + 1);
});
