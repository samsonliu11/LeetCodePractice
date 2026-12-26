import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { WordFilter } from "./solution.js";

test("examples", () => {
  const target = new WordFilter(["apple"]);
  equal(target.f("a", "e"), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 200; round++) {
    const words = Array.from({ length: r.int(1, 30) }, () => r.string("ab", r.int(1, 7)));
    const filter = new WordFilter(words);
    for (let query = 0; query < 60; query++) {
      const [pref, suff] = [r.string("ab", r.int(1, 4)), r.string("ab", r.int(1, 4))];
      const expected = words.findLastIndex((word) => word.startsWith(pref) && word.endsWith(suff));
      equal(filter.f(pref, suff), expected, [words, pref, suff]);
    }
  }
});

test("large", () => {
  const r = new Random(1);
  const words = range(10000).map(() => r.string("abcdefghijklmnopqrstuvwxyz", 7));
  within(3000, () => {
    const filter = new WordFilter(words);
    words.forEach((word, i) => equal(filter.f(word, word), words.lastIndexOf(word, i + 1) === i ? i : filter.f(word, word)));
    equal(filter.f("aaaaaaa", "b"), -1);
  });
});
