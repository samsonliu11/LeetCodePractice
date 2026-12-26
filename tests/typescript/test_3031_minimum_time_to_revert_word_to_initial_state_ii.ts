import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { minimumTimeToInitialState } from "./solution.js";

test("examples", () => {
  equal(minimumTimeToInitialState("abacaba", 3), 2);
  equal(minimumTimeToInitialState("abacaba", 4), 1);
  equal(minimumTimeToInitialState("abcbabcd", 2), 4);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 5000; round++) {
    const word = r.string(r.pick(["ab", "aaab"]), r.int(1, 14));
    const k = r.int(1, word.length);
    let time = 1;
    while (!word.startsWith(word.slice(time * k))) time++;
    equal(minimumTimeToInitialState(word, k), time, [word, k]);
  }
});

test("large", () => {
  within(1000, () => {
    equal(minimumTimeToInitialState("a".repeat(1e6), 1), 1);
    equal(minimumTimeToInitialState("a".repeat(999999) + "b", 1), 1e6);
    equal(minimumTimeToInitialState("ab".repeat(5e5), 3), 2);
  });
});
