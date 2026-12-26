import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { isMatch } from "./solution.js";

test("examples", () => {
  equal(isMatch("aa", "a"), false);
  equal(isMatch("aa", "a*"), true);
  equal(isMatch("ab", ".*"), true);
});

test("random against the regular expression engine", () => {
  const r = new Random();
  for (let round = 0; round < 4000; round++) {
    const s = r.string("abc", r.int(1, 9));
    const p = Array.from({ length: r.int(1, 6) }, () => r.pick("abc.") + (r.bool() ? "*" : "")).join("");
    equal(isMatch(s, p), new RegExp(`^(?:${p})$`).test(s), [s, p]);
  }
});

test("repeated stars", () => {
  within(200, () => {
    equal(isMatch("a".repeat(20), "a*".repeat(10)), true);
    equal(isMatch("a".repeat(19) + "b", "a*".repeat(10)), false);
    equal(isMatch("ab", ".*c"), false);
  });
});
