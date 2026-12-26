import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minimumCost } from "./solution.js";

function brute(target: string, words: string[], costs: number[]): number {
  const best = [0];
  for (let end = 1; end <= target.length; end++) {
    best.push(Infinity);
    words.forEach((word, i) => {
      if (target.slice(0, end).endsWith(word)) best[end] = Math.min(best[end], best[end - word.length] + costs[i]);
    });
  }
  return best[target.length] === Infinity ? -1 : best[target.length];
}

test("examples", () => {
  equal(minimumCost("abcdef", ["abdef", "abc", "d", "def", "ef"], [100, 1, 1, 10, 5]), 7);
  equal(minimumCost("aaaa", ["z", "zz", "zzz"], [1, 10, 100]), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 4000; round++) {
    const target = r.string("aab", r.int(1, 12));
    const words = Array.from({ length: r.int(1, 8) }, () => r.string("aab", r.int(1, Math.min(5, target.length))));
    const costs = r.ints(words.length, 1, 12);
    equal(minimumCost(target, words, costs), brute(target, words, costs), [target, words, costs]);
  }
});

test("large", () => {
  // Every distinct length matches at every position.
  const nested = range(315, 1).map((length) => "a".repeat(length));
  equal(within(800, () => minimumCost("a".repeat(50000), nested, nested.map((w) => w.length))), 50000);
  equal(within(500, () => minimumCost("a".repeat(50000), ["a".repeat(49999)], [1])), -1);
  equal(within(500, () => minimumCost("ab".repeat(25000), ["a", "b"], [10000, 10000])), 5e8);
});
