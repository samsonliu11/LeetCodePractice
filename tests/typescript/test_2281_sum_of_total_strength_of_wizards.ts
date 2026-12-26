import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { totalStrength } from "./solution.js";

function brute(strength: number[]): number {
  let total = 0n;
  for (let i = 0; i < strength.length; i++) {
    for (let j = i; j < strength.length; j++) {
      const group = strength.slice(i, j + 1);
      total += BigInt(Math.min(...group)) * BigInt(group.reduce((a, b) => a + b, 0));
    }
  }
  return Number(total % 1000000007n);
}

test("examples", () => {
  equal(totalStrength([1, 3, 1, 2]), 44);
  equal(totalStrength([5, 4, 6]), 213);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const strength = r.ints(r.int(1, 12), 1, r.pick([2, 10, 1000000000]));
    equal(totalStrength(strength), brute(strength), strength);
  }
});

test("large", () => {
  const n = 100000;
  // Equal strengths s: s^2 times the total length of all groups, n (n + 1) (n + 2) / 6.
  const lengths = (BigInt(n) * BigInt(n + 1) * BigInt(n + 2)) / 6n;
  equal(within(2000, () => totalStrength(Array(n).fill(1e9))), Number((10n ** 18n * lengths) % 1000000007n));
  // Increasing 1..n: the group i..j contributes i times its sum.
  let expected = 0n;
  let [sum, pairs] = [0n, 0n];
  for (let i = BigInt(n); i > 0n; i--) {
    // sum of (i + ... + j) over all j >= i.
    pairs += BigInt(n) - i + 1n;
    sum += i * (BigInt(n) - i + 1n);
    expected += i * sum;
  }
  equal(within(2000, () => totalStrength(range(n, 1))), Number(expected % 1000000007n));
  equal(pairs, lengths * 0n + (BigInt(n) * BigInt(n + 1)) / 2n);
});
