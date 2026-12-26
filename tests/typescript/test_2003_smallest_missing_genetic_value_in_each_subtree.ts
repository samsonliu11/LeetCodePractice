import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { smallestMissingValueSubtree } from "./solution.js";

test("examples", () => {
  equal(smallestMissingValueSubtree([-1, 0, 0, 2], [1, 2, 3, 4]), [5, 1, 1, 1]);
  equal(smallestMissingValueSubtree([-1, 0, 1, 0, 3, 3], [5, 4, 6, 2, 1, 3]), [7, 1, 1, 4, 2, 1]);
  equal(smallestMissingValueSubtree([-1, 2, 3, 0, 2, 4, 1], [2, 3, 4, 5, 6, 7, 8]), [1, 1, 1, 1, 1, 1, 1]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const n = r.int(2, 14);
    const parents = r.parents(n, r.int(1, n));
    const nums = r.shuffle(range(n + r.int(0, 2), r.bool(0.9) ? 1 : 2)).slice(0, n);
    const values = nums.map((value) => new Set([value]));
    range(n).forEach((v) => {
      for (let up = parents[v]; up >= 0; up = parents[up]) values[up].add(nums[v]);
    });
    const expected = values.map((set) => range(n + 4, 1).find((value) => !set.has(value)));
    equal(smallestMissingValueSubtree(parents, nums), expected, [parents, nums]);
  }
});

test("large", () => {
  const n = 100000;
  const chain = within(2000, () => smallestMissingValueSubtree(range(n, -1), range(n).map((v) => n - v)));
  equal([chain[0], chain[n - 1]], [n + 1, 2]);
  const star = within(2000, () => smallestMissingValueSubtree([-1, ...Array<number>(n - 1).fill(0)], range(n, 1)));
  equal([star[0], star[5]], [n + 1, 1]);
});
