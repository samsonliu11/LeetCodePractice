import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { findNumOfValidWords } from "./solution.js";

test("examples", () => {
  equal(findNumOfValidWords(["aaaa", "asas", "able", "ability", "actt", "actor", "access"], ["aboveyz", "abrodyz", "abslute", "absoryz", "actresz", "gaswxyz"]), [1, 1, 3, 2, 4, 0]);
  equal(findNumOfValidWords(["apple", "pleas", "please"], ["aelwxyz", "aelpxyz", "aelpsxy", "saelpxy", "xaelpsy"]), [0, 1, 3, 2, 0]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const words = range(r.int(1, 20)).map(() => r.string(r.pick(["abc", "abcdefgh", "xyzab"]), r.int(4, 7)));
    const puzzles = range(r.int(1, 5)).map(() => r.shuffle([..."abcdefghxyz"]).slice(0, 7).join(""));
    const expected = puzzles.map(
      (puzzle) => words.filter((word) => word.includes(puzzle[0]) && [...word].every((c) => puzzle.includes(c))).length,
    );
    equal(findNumOfValidWords(words, puzzles), expected, [words, puzzles]);
  }
});

test("large", () => {
  const words = Array<string>(100000).fill("abcdefg".repeat(7) + "z");
  equal(within(2000, () => findNumOfValidWords(words, Array(10000).fill("zabcdef"))), Array(10000).fill(0));
  words.fill("gfedcba".repeat(7));
  equal(within(2000, () => findNumOfValidWords(words, Array(10000).fill("abcdefg"))), Array(10000).fill(100000));
});
