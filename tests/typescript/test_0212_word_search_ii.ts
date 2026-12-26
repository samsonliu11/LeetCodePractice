import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { findWords } from "./solution.js";

function onBoard(board: string[][], word: string): boolean {
  const search = (i: number, j: number, k: number, used: Set<string>): boolean => {
    const key = `${i},${j}`;
    if (board[i]?.[j] !== word[k] || used.has(key)) return false;
    if (k === word.length - 1) return true;
    const next = new Set(used).add(key);
    return [[0, 1], [1, 0], [0, -1], [-1, 0]].some(([di, dj]) => search(i + di, j + dj, k + 1, next));
  };
  return board.some((row, i) => row.some((_, j) => search(i, j, 0, new Set())));
}

test("examples", () => {
  equal(sorted(findWords([["o", "a", "a", "n"], ["e", "t", "a", "e"], ["i", "h", "k", "r"], ["i", "f", "l", "v"]], ["oath", "pea", "eat", "rain"])), sorted(["eat", "oath"]));
  equal(sorted(findWords([["a", "b"], ["c", "d"]], ["abcb"])), sorted([]));
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const columns = r.int(1, 4);
    const board = Array.from({ length: r.int(1, 4) }, () => [...r.string("abc", columns)]);
    const words = [...new Set(Array.from({ length: r.int(1, 20) }, () => r.string("abc", r.int(1, 6))))];
    equal(sorted(findWords(board, words)), sorted(words.filter((word) => onBoard(board, word))), [board, words]);
  }
});

test("large", () => {
  const board = Array.from({ length: 12 }, () => Array<string>(12).fill("a"));
  board[11][11] = "b";
  const dead = range(30000).map((i) => "a".repeat(6) + i.toString(26).padStart(4, "0").replace(/./g, (c) =>
    String.fromCharCode(97 + parseInt(c, 26))));
  const expected = dead.filter((word) => /^a+b?a*$/.test(word));
  equal(sorted(within(2000, () => findWords(board, dead))), sorted(expected));
});
