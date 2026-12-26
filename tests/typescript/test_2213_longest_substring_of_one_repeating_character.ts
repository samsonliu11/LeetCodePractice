import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { longestRepeating } from "./solution.js";

test("examples", () => {
  equal(longestRepeating("babacc", "bcb", [1, 3, 3]), [3, 3, 4]);
  equal(longestRepeating("abyzz", "aa", [2, 1]), [2, 3]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const s = r.string(r.pick(["ab", "abc", "aaab"]), r.int(1, 17));
    const k = r.int(1, 10);
    const characters = r.string("aab", k);
    const indices = r.ints(k, 0, s.length - 1);
    const letters = [...s];
    const expected = indices.map((index, i) => {
      letters[index] = characters[i];
      return Math.max(...(letters.join("").match(/(.)\1*/g) ?? []).map((run) => run.length));
    });
    equal(longestRepeating(s, characters, indices), expected, [s, characters, indices]);
  }
});

test("large", () => {
  const n = 100000;
  const answer = within(2000, () => longestRepeating("a".repeat(n), "ba".repeat(n / 2), range(n).map((i) => i >> 1)));
  equal([answer[0], answer[1], answer[n - 2]], [n - 1, n, n / 2]);
});
