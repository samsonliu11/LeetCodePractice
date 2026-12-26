import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { gcdSort } from "./solution.js";

function brute(nums: number[]): boolean {
  const gcd = (a: number, b: number): number => (b === 0 ? a : gcd(b, a % b));
  const reached = new Map([[nums.join(), nums]]);
  for (const order of reached.values()) {
    for (let i = 0; i < order.length; i++) {
      for (let j = 0; j < i; j++) {
        if (gcd(order[i], order[j]) === 1) continue;
        const next = order.with(i, order[j]).with(j, order[i]);
        reached.set(next.join(), next);
      }
    }
  }
  return reached.has(sorted(nums).join());
}

test("examples", () => {
  equal(gcdSort([7, 21, 3]), true);
  equal(gcdSort([5, 2, 6, 2]), false);
  equal(gcdSort([10, 5, 9, 3, 15]), true);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const nums = r.ints(r.int(1, 5), 2, r.pick([10, 40]));
    equal(gcdSort(nums), brute(nums), nums);
  }
});

test("large", () => {
  const nums = range(30000).map((i) => 100000 - 2 * i);
  equal(within(2000, () => gcdSort(nums)), true);
  equal(within(2000, () => gcdSort([99991, ...nums.slice(1)])), false);
});
