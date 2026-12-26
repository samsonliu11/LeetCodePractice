import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { shortestPalindrome } from "./solution.js";

function brute(s: string): string {
  for (let added = 0; ; added++) {
    const text = [...s.slice(s.length - added)].reverse().join("") + s;
    if (text === [...text].reverse().join("")) return text;
  }
}

test("examples", () => {
  equal(shortestPalindrome("aacecaaa"), "aaacecaaa");
  equal(shortestPalindrome("abcd"), "dcbabcd");
});

test("random", () => {
  const r = new Random();
  equal(shortestPalindrome(""), "");
  for (let round = 0; round < 4000; round++) {
    const s = r.string(r.pick(["ab", "abc", "aaab"]), r.int(1, 14));
    equal(shortestPalindrome(s), brute(s), s);
  }
});

test("large", () => {
  within(300, () => {
    equal(shortestPalindrome("a".repeat(50000)), "a".repeat(50000));
    equal(shortestPalindrome("a".repeat(49999) + "b"), "b" + "a".repeat(49999) + "b");
    equal(shortestPalindrome("ab".repeat(25000)), "b" + "ab".repeat(25000));
  });
});
