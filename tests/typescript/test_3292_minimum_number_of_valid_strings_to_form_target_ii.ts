import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minValidStrings } from "./solution.js";

function brute(words: string[], target: string): number {
  const best = [0];
  for (let end = 1; end <= target.length; end++) {
    best.push(Infinity);
    for (let start = 0; start < end; start++) {
      const piece = target.slice(start, end);
      if (words.some((word) => word.startsWith(piece))) best[end] = Math.min(best[end], best[start] + 1);
    }
  }
  return best[target.length] === Infinity ? -1 : best[target.length];
}

test("examples", () => {
  equal(minValidStrings(["abc", "aaaaa", "bcdef"], "aabcdabc"), 3);
  equal(minValidStrings(["abababab", "ab"], "ababaababa"), 2);
  equal(minValidStrings(["abcdef"], "xyz"), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 4000; round++) {
    const words = Array.from({ length: r.int(1, 5) }, () => r.string("aabc", r.int(1, 7)));
    const target = r.string(r.pick(["ab", "aabc"]), r.int(1, 12));
    equal(minValidStrings(words, target), brute(words, target), [words, target]);
  }
});

test("large", () => {
  equal(within(400, () => minValidStrings(["a".repeat(50000), "a".repeat(49999) + "b"], "a".repeat(50000))), 1);
  equal(within(400, () => minValidStrings(["a".repeat(50000)], "a".repeat(49999) + "b")), -1);
  const words = range(100).map((i) => "ab".repeat(499) + String.fromCharCode(97 + (i % 26)));
  equal(within(400, () => minValidStrings(words, "ab".repeat(25000))), 51);
});
