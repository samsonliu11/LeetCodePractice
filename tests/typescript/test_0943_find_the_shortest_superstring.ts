import test from "node:test";

import { Random, equal, ok, permutations, range, within } from "./helpers.js";
import { shortestSuperstring } from "./solution.js";

function check(words: string[], length: number): void {
  const result = shortestSuperstring(words);
  ok(words.every((word) => result.includes(word)), [words, result]);
  equal(result.length, length, [words, result]);
}

test("examples", () => {
  check(["alex", "loves", "leetcode"], 17);
  check(["catg", "ctaagt", "gcta", "ttca", "atgcatc"], 16);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const all = [...new Set(range(r.int(1, 5)).map(() => r.string(r.pick(["ab", "abc"]), r.int(1, 6))))];
    const words = all.filter((word) => all.every((other) => other === word || !other.includes(word)));
    let best = Infinity;
    for (const order of permutations(words)) {
      const merged = order.reduce((text, word) => {
        let start = Math.max(0, text.length - word.length);
        while (!word.startsWith(text.slice(start))) start++;
        return text.slice(0, start) + word;
      }, "");
      best = Math.min(best, merged.length);
    }
    check(words, best);
  }
});

test("large", () => {
  // The starts 5 * i modulo 26 leave a largest gap of 4, so 22 letters come before the last word.
  const cycle = "abcdefghijklmnopqrstuvwxyz".repeat(3);
  within(2000, () => check(range(12).map((i) => cycle.slice(5 * i, 5 * i + 20)), 42));
  within(2000, () => check(range(12).map((i) => String.fromCharCode(97 + i).repeat(20)), 240));
});
