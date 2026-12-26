import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { longestPrefix } from "./solution.js";

test("examples", () => {
  equal(longestPrefix("level"), "l");
  equal(longestPrefix("ababab"), "abab");
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 5000; round++) {
    const s = r.string(r.pick(["ab", "aaab", "abc"]), r.int(1, 16));
    let length = s.length - 1;
    while (!s.endsWith(s.slice(0, length))) length--;
    equal(longestPrefix(s), s.slice(0, length), s);
  }
});

test("large", () => {
  within(150, () => {
    equal(longestPrefix("a".repeat(100000)).length, 99999);
    equal(longestPrefix("a".repeat(99999) + "b"), "");
    equal(longestPrefix(("a".repeat(49999) + "b").repeat(2)).length, 50000);
  });
});
