import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { longestDupSubstring } from "./solution.js";

function check(s: string, answer: string): void {
  if (answer) ok(s.indexOf(answer) !== s.lastIndexOf(answer), [s, answer]);
}

test("examples", () => {
  equal(longestDupSubstring("banana"), "ana");
  equal(longestDupSubstring("abcd"), "");
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 4000; round++) {
    const s = r.string(r.pick(["ab", "abc", "abcdef"]), r.int(2, 20));
    const answer = longestDupSubstring(s);
    check(s, answer);
    const longer = answer.length + 1;
    ok(range(s.length).every((i) => i + longer > s.length || s.indexOf(s.slice(i, i + longer), i + 1) < 0), [s, answer]);
  }
});

test("large", () => {
  within(400, () => {
    equal(longestDupSubstring("a".repeat(30000)), "a".repeat(29999));
    equal(longestDupSubstring("ab".repeat(15000)), "ab".repeat(14999));
  });
  const block = new Random(2).string("abcdefghijklmnopqrstuvwxyz", 14999);
  equal(within(400, () => longestDupSubstring(`${block}yz${block}`)).length >= 14999, true);
});
