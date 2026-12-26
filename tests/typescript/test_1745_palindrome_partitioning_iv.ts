import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { checkPartitioning } from "./solution.js";

function brute(s: string): boolean {
  const palindrome = (text: string): boolean => text === [...text].reverse().join("");
  return range(s.length - 2, 1).some((i) => palindrome(s.slice(0, i)) &&
    range(s.length - i - 1, i + 1).some((j) => palindrome(s.slice(i, j)) && palindrome(s.slice(j))));
}

test("examples", () => {
  equal(checkPartitioning("abcbdd"), true);
  equal(checkPartitioning("bcbddxy"), false);
});

test("random", () => {
  const r = new Random();
  const seen = { true: 0, false: 0 };
  for (let round = 0; round < 5000; round++) {
    const s = r.string(r.pick(["ab", "abc", "abcd"]), r.int(3, 12));
    const expected = brute(s);
    seen[`${expected}`]++;
    equal(checkPartitioning(s), expected, s);
  }
  ok(Math.min(seen.true, seen.false) > 500, seen);
});

test("large", () => {
  within(200, () => {
    equal(checkPartitioning("a".repeat(2000)), true);
    equal(checkPartitioning("a".repeat(998) + "bc" + "a".repeat(1000)), false);
    equal(checkPartitioning("ab".repeat(999) + "cd"), false);
  });
});
