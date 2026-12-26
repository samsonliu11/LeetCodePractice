import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { countPrefixSuffixPairs } from "./solution.js";

test("examples", () => {
  equal(countPrefixSuffixPairs(["a", "aba", "ababa", "aa"]), 4);
  equal(countPrefixSuffixPairs(["pa", "papa", "ma", "mama"]), 2);
  equal(countPrefixSuffixPairs(["abab", "ab"]), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const words = Array.from({ length: r.int(1, 10) }, () => r.string("ab", r.int(1, 6)));
    let expected = 0;
    words.forEach((a, i) => words.slice(i + 1).forEach((b) => (expected += b.startsWith(a) && b.endsWith(a) ? 1 : 0)));
    equal(countPrefixSuffixPairs(words), expected, words);
  }
});

test("large", () => {
  // The pair count exceeds 2^32.
  equal(within(500, () => countPrefixSuffixPairs(Array<string>(100000).fill("abcde"))), (100000 * 99999) / 2);
  const chain = range(990, 1).map((length) => "a".repeat(length));
  equal(within(500, () => countPrefixSuffixPairs(chain)), (990 * 989) / 2);
  const r = new Random(1);
  const long = range(5).map(() => r.string("abcdefghijklmnopqrstuvwxyz", 100000));
  equal(within(1500, () => countPrefixSuffixPairs(long)), 0);
});
