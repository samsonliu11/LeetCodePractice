import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { palindromePairs } from "./solution.js";

function brute(words: string[]): number[][] {
  return words.flatMap((a, i) => words.flatMap((b, j) => {
    const text = a + b;
    return i !== j && text === [...text].reverse().join("") ? [[i, j]] : [];
  }));
}

test("examples", () => {
  equal(sorted(palindromePairs(["abcd", "dcba", "lls", "s", "sssll"])), sorted([[0, 1], [1, 0], [3, 2], [2, 4]]));
  equal(sorted(palindromePairs(["bat", "tab", "cat"])), sorted([[0, 1], [1, 0]]));
  equal(sorted(palindromePairs(["a", ""])), sorted([[0, 1], [1, 0]]));
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const words = [...new Set(Array.from({ length: r.int(1, 12) }, () => r.string("aab", r.int(0, 5))))];
    equal(sorted(palindromePairs(words)), sorted(brute(words)), words);
  }
});

test("large", () => {
  const nested = range(301).map((length) => "a".repeat(length));
  equal(within(500, () => palindromePairs(nested)).length, 301 * 300);
  const r = new Random(1);
  const long = [...new Set(range(5000).map(() => r.string("ab", 12) + "c".repeat(288)))];
  equal(within(3000, () => palindromePairs(long)), []);
});
