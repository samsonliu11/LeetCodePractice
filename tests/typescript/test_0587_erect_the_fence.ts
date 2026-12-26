import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { outerTrees } from "./solution.js";

test("examples", () => {
  equal(sorted(outerTrees([[1, 1], [2, 2], [2, 0], [2, 4], [3, 3], [4, 2]])), sorted([[1, 1], [2, 0], [4, 2], [3, 3], [2, 4]]));
  equal(sorted(outerTrees([[1, 2], [2, 2], [4, 2]])), sorted([[4, 2], [2, 2], [1, 2]]));
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const size = r.pick([3, 5, 100]);
    const cells = new Set(range(r.int(1, 14)).map(() => r.int(0, size) * 101 + r.int(0, size)));
    const trees = r.shuffle([...cells]).map((cell) => [Math.floor(cell / 101), cell % 101]);
    // A tree is on the fence if all trees lie on one side of some line through it.
    const outer = trees.filter(([x, y]) =>
      trees.length === 1 || trees.some(([a, b]) => (a !== x || b !== y) && trees.every(([c, d]) => (a - x) * (d - y) >= (b - y) * (c - x))));
    equal(sorted(outerTrees(trees)), sorted(outer), trees);
  }
});

test("large", () => {
  const trees = range(3000).map((i) => [i % 55, Math.floor(i / 55)]);
  const outer = trees.filter(([x, y]) => x === 0 || y === 0 || y === 54 || (x === 54 && y < 54) || (x === 29 && y === 54));
  equal(sorted(within(2000, () => outerTrees(trees))), sorted(outer));
  equal(outerTrees(range(101).map((x) => [x, x])).length, 101);
});
