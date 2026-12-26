import test from "node:test";

import { Random, equal, range, tuples, within } from "./helpers.js";
import { isSolvable } from "./solution.js";

function brute(words: string[], result: string): boolean {
  const letters = [...new Set([...words, result].join(""))];
  const value = (word: string, digits: Map<string, number>): number => [...word].reduce((sum, c) => 10 * sum + (digits.get(c) ?? 0), 0);
  for (const picks of tuples(range(10), letters.length)) {
    if (new Set(picks).size < picks.length) continue;
    const digits = new Map(letters.map((letter, i) => [letter, picks[i]]));
    if ([...words, result].some((word) => word.length > 1 && digits.get(word[0]) === 0)) continue;
    if (words.reduce((sum, word) => sum + value(word, digits), 0) === value(result, digits)) return true;
  }
  return false;
}

test("examples", () => {
  equal(isSolvable(["SEND", "MORE"], "MONEY"), true);
  equal(isSolvable(["SIX", "SEVEN", "SEVEN"], "TWENTY"), true);
  equal(isSolvable(["LEET", "CODE"], "POINT"), false);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 250; round++) {
    const letters = r.pick(["AB", "ABC", "ABCD"]);
    const words = range(r.int(2, 3)).map(() => r.string(letters, r.int(1, 3)));
    const result = r.string(letters, r.int(1, 4));
    equal(isSolvable(words, result), brute(words, result), [words, result]);
  }
});

test("large", () => {
  equal(within(2000, () => isSolvable(["ABCDEFG", "HIJABCD", "EFGHIJA", "BCDEFGH", "IJABCDE"], "JJJJJJJ")), false);
  equal(within(2000, () => isSolvable(["A", "B"], "A")), true);
  equal(within(2000, () => isSolvable(["THIS", "IS", "TOO"], "FUNNY")), true);
});
