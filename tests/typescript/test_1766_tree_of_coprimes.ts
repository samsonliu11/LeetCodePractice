import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { getCoprimes } from "./solution.js";

test("examples", () => {
  equal(getCoprimes([2, 3, 3, 2], [[0, 1], [1, 2], [1, 3]]), [-1, 0, 0, 1]);
  equal(getCoprimes([5, 6, 10, 2, 3, 6, 15], [[0, 1], [0, 2], [1, 3], [1, 4], [2, 5], [2, 6]]), [-1, 0, -1, 0, 0, 0, -1]);
});

test("random", () => {
  const r = new Random();
  const gcd = (a: number, b: number): number => (b ? gcd(b, a % b) : a);
  for (let round = 0; round < 2000; round++) {
    const n = r.int(1, 12);
    const parent = r.parents(n, r.int(1, n));
    const edges = r.shuffle(range(n - 1, 1).map((v) => (r.bool() ? [v, parent[v]] : [parent[v], v])));
    const nums = range(n).map(() => r.pick([1, 2, 3, 4, 6, 9, 10, 15, 30, 49, 50]));
    const expected = nums.map((value, v) => {
      let up = parent[v];
      while (up >= 0 && gcd(value, nums[up]) !== 1) up = parent[up];
      return up;
    });
    equal(getCoprimes(nums, edges), expected, [nums, edges]);
  }
});

test("large", () => {
  const n = 100000;
  const path = range(n - 1).map((v) => [v, v + 1]);
  const answer = within(2000, () => getCoprimes(range(n).map((v) => (v ? 50 : 49)), path));
  equal(answer.slice(1).every((v) => v === 0), true);
});
