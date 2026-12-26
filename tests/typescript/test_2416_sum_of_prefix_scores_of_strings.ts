import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { sumPrefixScores } from "./solution.js";

test("examples", () => {
  equal(sumPrefixScores(["abc", "ab", "bc", "b"]), [5, 4, 3, 2]);
  equal(sumPrefixScores(["abcd"]), [4]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const words = Array.from({ length: r.int(1, 10) }, () => r.string("abc", r.int(1, 6)));
    const expected = words.map((word) => {
      const prefixes = range(word.length, 1).map((length) => word.slice(0, length));
      return prefixes.reduce((total, prefix) => total + words.filter((other) => other.startsWith(prefix)).length, 0);
    });
    equal(sumPrefixScores(words), expected, words);
  }
});

test("large", () => {
  equal(within(400, () => sumPrefixScores(Array<string>(1000).fill("z".repeat(1000)))), Array(1000).fill(1e6));
  const r = new Random(1);
  const words = range(1000).map(() => r.string("abcdefghijklmnopqrstuvwxyz", 1000));
  equal(within(1000, () => sumPrefixScores(words)).length, 1000);
});
