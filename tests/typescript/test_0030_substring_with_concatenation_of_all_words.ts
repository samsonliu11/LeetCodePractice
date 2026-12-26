import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { findSubstring } from "./solution.js";

function brute(s: string, words: string[]): number[] {
  const size = words[0].length;
  const total = size * words.length;
  const wanted = sorted(words);
  return range(Math.max(0, s.length - total + 1)).filter((i) => {
    const pieces = words.map((_, k) => s.slice(i + k * size, i + (k + 1) * size));
    return JSON.stringify(sorted(pieces)) === JSON.stringify(wanted);
  });
}

test("examples", () => {
  equal(sorted(findSubstring("barfoothefoobarman", ["foo", "bar"])), sorted([0, 9]));
  equal(sorted(findSubstring("wordgoodgoodgoodbestword", ["word", "good", "best", "word"])), sorted([]));
  equal(sorted(findSubstring("barfoofoobarthefoobarman", ["bar", "foo", "the"])), sorted([6, 9, 12]));
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 4000; round++) {
    const size = r.int(1, 3);
    const words = Array.from({ length: r.int(1, 4) }, () => r.string("ab", size));
    const s = r.string(r.pick(["ab", "aab", "abc"]), r.int(1, 24));
    equal(sorted(findSubstring(s, words)), brute(s, words), [s, words]);
  }
});

test("large", () => {
  within(600, () => {
    equal(findSubstring("a".repeat(10000), Array<string>(5000).fill("a")).length, 5001);
    equal(findSubstring("ab".repeat(5000), Array<string>(300).fill("ab".repeat(15))).length, 501);
    equal(findSubstring("a", Array<string>(5000).fill("a".repeat(30))), []);
  });
});
