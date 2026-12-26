import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { minWindow } from "./solution.js";

function covers(window: string, t: string): boolean {
  return [...new Set(t)].every((c) => window.split(c).length >= t.split(c).length);
}

function brute(s: string, t: string): string[] {
  for (let length = t.length; length <= s.length; length++) {
    const windows = range(s.length - length + 1).map((i) => s.slice(i, i + length)).filter((w) => covers(w, t));
    if (windows.length) return windows;
  }
  return [""];
}

test("examples", () => {
  equal(minWindow("ADOBECODEBANC", "ABC"), "BANC");
  equal(minWindow("a", "a"), "a");
  equal(minWindow("a", "aa"), "");
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 4000; round++) {
    const s = r.string("abC", r.int(1, 14));
    const t = r.string("abC", r.int(1, 5));
    // The statement promises a unique answer; any shortest window is accepted here.
    ok(brute(s, t).includes(minWindow(s, t)), [s, t]);
  }
});

test("large", () => {
  within(150, () => {
    const half = "a".repeat(25000) + "b".repeat(25000);
    equal(minWindow("a".repeat(50000) + "b".repeat(50000), half), half);
    equal(minWindow("a".repeat(100000), "a".repeat(99999) + "z"), "");
  });
});
