import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { maximumScore } from "./solution.js";

test("examples", () => {
  equal(maximumScore([8, 3, 9, 3, 8], 2), 81);
  equal(maximumScore([19, 12, 14, 6, 10, 18], 3), 4788);
});

test("random", () => {
  const r = new Random();
  const primeScore = (x: number): number => range(x, 2).filter((p) => x % p === 0 && range(p - 2, 2).every((d) => p % d !== 0)).length;
  for (let round = 0; round < 600; round++) {
    const nums = r.ints(r.int(1, 8), 1, r.pick([6, 40, 210]));
    const scores = nums.map(primeScore);
    const picked: number[] = [];
    for (let i = 0; i < nums.length; i++) {
      for (let j = i; j < nums.length; j++) {
        const most = Math.max(...scores.slice(i, j + 1));
        picked.push(nums[scores.indexOf(most, i)]);
      }
    }
    const k = r.int(1, picked.length);
    const best = sorted(picked).slice(-k).reduce((product, x) => (product * BigInt(x)) % 1000000007n, 1n);
    equal(maximumScore(nums, k), Number(best), [nums, k]);
  }
});

test("large", () => {
  const power = (base: bigint, exponent: bigint): bigint =>
    exponent === 0n ? 1n : (power((base * base) % 1000000007n, exponent / 2n) * (exponent % 2n ? base : 1n)) % 1000000007n;
  equal(within(2000, () => maximumScore(Array(100000).fill(99991), 1e9)), Number(power(99991n, 10n ** 9n)));
  // The element with the highest prime score wins every subarray around the middle.
  const nums = Array<number>(100000).fill(1).fill(30030, 50000, 50001);
  equal(within(2000, () => maximumScore(nums, 1e9)), Number(power(30030n, 10n ** 9n)));
});
