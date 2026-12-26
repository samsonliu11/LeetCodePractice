import test from "node:test";

import { equal, permutations, range, within } from "./helpers.js";
import { numPermsDISequence } from "./solution.js";

test("examples", () => {
  equal(numPermsDISequence("DID"), 5);
  equal(numPermsDISequence("D"), 1);
});

test("all short sequences", () => {
  for (let n = 1; n <= 6; n++) {
    const counts = new Map<string, number>();
    for (const order of permutations(range(n + 1))) {
      const pattern = range(n).map((i) => (order[i] < order[i + 1] ? "I" : "D")).join("");
      counts.set(pattern, (counts.get(pattern) ?? 0) + 1);
    }
    for (const [pattern, count] of counts) equal(numPermsDISequence(pattern), count, pattern);
  }
});

test("large", () => {
  equal(within(2000, () => numPermsDISequence("I".repeat(200))), 1);
  // A single descent at any of n positions: C(n + 1, i) - 1 ways.
  equal(numPermsDISequence("I".repeat(99) + "D" + "I".repeat(100)), (() => {
    let choose = 1n;
    for (let i = 1n; i <= 100n; i++) choose = (choose * (201n - i)) / i;
    return Number((choose * 201n / 101n - 1n) % 1000000007n);
  })());
});
