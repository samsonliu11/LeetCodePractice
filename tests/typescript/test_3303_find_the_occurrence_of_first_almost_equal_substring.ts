import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minStartingIndex } from "./solution.js";

test("examples", () => {
  equal(minStartingIndex("abcdefg", "bcdffg"), 1);
  equal(minStartingIndex("ababbababa", "bacaba"), 4);
  equal(minStartingIndex("abcd", "dba"), -1);
  equal(minStartingIndex("dde", "d"), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 5000; round++) {
    const s = r.string("abc", r.int(2, 16));
    const pattern = r.string("abc", r.int(1, Math.min(6, s.length - 1)));
    const expected = range(s.length - pattern.length + 1).findIndex((i) =>
      [...pattern].filter((c, k) => c !== s[i + k]).length <= 1);
    equal(minStartingIndex(s, pattern), expected, [s, pattern]);
  }
});

test("large", () => {
  within(300, () => {
    equal(minStartingIndex("a".repeat(100000), "a".repeat(49998) + "bb"), -1);
    equal(minStartingIndex("a".repeat(50000) + "b".repeat(50000), "a" + "b".repeat(49998) + "a"), 49999);
    equal(minStartingIndex("a".repeat(100000), "a".repeat(99998) + "b"), 0);
  });
});
