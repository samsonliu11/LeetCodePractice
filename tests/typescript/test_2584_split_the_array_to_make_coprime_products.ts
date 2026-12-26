import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { findValidSplit } from "./solution.js";

test("examples", () => {
  equal(findValidSplit([4, 7, 8, 15, 3, 5]), 2);
  equal(findValidSplit([4, 7, 15, 8, 3, 5]), -1);
});

test("random", () => {
  const r = new Random();
  const gcd = (a: bigint, b: bigint): bigint => (b === 0n ? a : gcd(b, a % b));
  const product = (values: number[]): bigint => values.reduce((result, value) => result * BigInt(value), 1n);
  for (let round = 0; round < 2000; round++) {
    const nums = r.pick([() => r.ints(r.int(1, 7), 1, 12), () => range(r.int(1, 7)).map(() => r.pick([1, 4, 6, 9, 35, 121, 999983, 994009]))])();
    const expected = range(nums.length - 1).findIndex((i) => gcd(product(nums.slice(0, i + 1)), product(nums.slice(i + 1))) === 1n);
    equal(findValidSplit(nums), expected, nums);
  }
});

test("large", () => {
  equal(within(2000, () => findValidSplit(Array(10000).fill(999983))), -1);
  equal(within(2000, () => findValidSplit([...Array(9999).fill(999983), 999979])), 9998);
  equal(findValidSplit([1]), -1);
});
