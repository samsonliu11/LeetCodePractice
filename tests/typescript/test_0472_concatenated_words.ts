import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { findAllConcatenatedWordsInADict } from "./solution.js";

function brute(words: string[]): string[] {
  return words.filter((word) => {
    const shorter = words.filter((other) => other.length < word.length);
    return shorter.length > 0 && new RegExp(`^(?:${shorter.join("|")})+$`).test(word);
  });
}

test("examples", () => {
  equal(sorted(findAllConcatenatedWordsInADict(["cat", "cats", "catsdogcats", "dog", "dogcatsdog", "hippopotamuses", "rat", "ratcatdogcat"])), sorted(["catsdogcats", "dogcatsdog", "ratcatdogcat"]));
  equal(sorted(findAllConcatenatedWordsInADict(["cat", "dog", "catdog"])), sorted(["catdog"]));
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const words = [...new Set(Array.from({ length: r.int(1, 10) }, () => r.string("abc", r.int(1, 7))))];
    equal(sorted(findAllConcatenatedWordsInADict(words)), sorted(brute(words)), words);
  }
});

test("large", () => {
  equal(within(200, () => findAllConcatenatedWordsInADict(range(30, 1).map((n) => "a".repeat(n)))).length, 29);
  const r = new Random(1);
  const words = [...new Set(range(3300).map(() => "a".repeat(20) + r.string("abc", 10)))];
  equal(within(1500, () => findAllConcatenatedWordsInADict([...words, "a"])).length, words.filter((w) => /^a+$/.test(w)).length);
});
