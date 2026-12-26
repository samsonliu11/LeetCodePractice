import test from "node:test";

import { equal, permutations, range, tuples } from "./helpers.js";
import { judgePoint24 } from "./solution.js";

const operations = [
  (a: number, b: number): number => a + b,
  (a: number, b: number): number => a - b,
  (a: number, b: number): number => a * b,
  (a: number, b: number): number => a / b,
];

function brute(cards: number[]): boolean {
  for (const [a, b, c, d] of permutations(cards)) {
    for (const [f, g, h] of tuples(operations, 3)) {
      const values = [h(g(f(a, b), c), d), h(f(a, g(b, c)), d), g(f(a, b), h(c, d)), f(a, h(g(b, c), d)), f(a, g(b, h(c, d)))];
      if (values.some((value) => Math.abs(value - 24) < 1e-9)) return true;
    }
  }
  return false;
}

test("examples", () => {
  equal(judgePoint24([4, 1, 8, 7]), true);
  equal(judgePoint24([1, 2, 1, 2]), false);
});

test("all hands", () => {
  for (const cards of tuples(range(9, 1), 4)) {
    if (cards.every((card, i) => i === 0 || cards[i - 1] <= card)) equal(judgePoint24(cards), brute(cards), cards);
  }
});

test("needs fractions", () => {
  equal(judgePoint24([3, 3, 8, 8]), true);
  equal(judgePoint24([1, 5, 5, 5]), true);
  equal(judgePoint24([1, 1, 1, 1]), false);
});
