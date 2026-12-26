import test from "node:test";

import { Random, equal, tree, treeValues, within } from "./helpers.js";
import { serialize, deserialize } from "./solution.js";

const roundTrip = (values: (number | null)[]): (number | null)[] => treeValues(deserialize(serialize(tree(values))));

test("examples", () => {
  equal(roundTrip([1, 2, 3, null, null, 4, 5]), [1, 2, 3, null, null, 4, 5]);
  equal(roundTrip([]), []);
});

test("random round trips", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const root = r.binaryTree(r.int(0, 25), () => r.int(-1000, 1000));
    equal(treeValues(deserialize(serialize(root))), treeValues(root));
  }
});

test("chains of 10000 nodes", () => {
  for (const side of ["left", "right"] as const) {
    const root = new TreeNode(-1000);
    let tail = root;
    for (let i = 1; i < 10000; i++) tail = tail[side] = new TreeNode((i % 2001) - 1000);
    const copy = within(200, () => deserialize(serialize(root)));
    equal(treeValues(copy), treeValues(root));
  }
});
