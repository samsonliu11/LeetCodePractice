import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { makeStringSorted } from "./solution.js";

function brute(s: string): number {
  const letters = [...s];
  for (let count = 0; ; count++) {
    const i = letters.findLastIndex((c, at) => at > 0 && c < letters[at - 1]);
    if (i < 0) return count;
    let j = i;
    while (j + 1 < letters.length && letters[j + 1] < letters[i - 1]) j++;
    [letters[i - 1], letters[j]] = [letters[j], letters[i - 1]];
    letters.splice(i, letters.length, ...letters.slice(i).reverse());
  }
}

test("examples", () => {
  equal(makeStringSorted("cba"), 5);
  equal(makeStringSorted("aabaa"), 2);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 300; round++) {
    const s = r.string(r.pick(["ab", "abc", "abcxyz"]), r.int(1, 7));
    equal(makeStringSorted(s), brute(s), s);
  }
});

test("large", () => {
  // The largest of C(3000, 1500) arrangements.
  let choose = 1n;
  for (let i = 1n; i <= 1500n; i++) choose = (choose * (1500n + i)) / i;
  const s = "z".repeat(1500) + "a".repeat(1500);
  equal(within(2000, () => makeStringSorted(s)), Number((choose - 1n) % 1000000007n));
  equal(makeStringSorted("a".repeat(3000)), 0);
});
