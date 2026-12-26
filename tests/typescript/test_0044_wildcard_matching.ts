import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { isMatch } from "./solution.js";

test("examples", () => {
  equal(isMatch("aa", "a"), false);
  equal(isMatch("aa", "*"), true);
  equal(isMatch("cb", "?a"), false);
});

test("random against the regular expression engine", () => {
  const r = new Random();
  for (let round = 0; round < 5000; round++) {
    const s = r.string("ab", r.int(0, 10));
    const p = r.string("ab?*", r.int(0, 7));
    const expected = new RegExp(`^${p.replace(/\?/g, ".").replace(/\*+/g, ".*")}$`).test(s);
    equal(isMatch(s, p), expected, [s, p]);
  }
});

test("large", () => {
  within(500, () => {
    equal(isMatch("a".repeat(2000), "*" + "a".repeat(999) + "b"), false);
    equal(isMatch("a".repeat(2000), "*a".repeat(1000)), true);
    equal(isMatch("a".repeat(1999) + "b", "*a".repeat(999) + "*c"), false);
    equal(isMatch("", "*".repeat(2000)), true);
  });
});
