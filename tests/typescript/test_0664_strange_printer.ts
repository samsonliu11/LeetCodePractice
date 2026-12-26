import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { strangePrinter } from "./solution.js";

function brute(s: string): number {
  let layer = new Set([".".repeat(s.length)]);
  const seen = new Set(layer);
  for (let turns = 0; ; turns++) {
    if (layer.has(s)) return turns;
    const next = new Set<string>();
    for (const paper of layer) {
      for (const c of new Set(s)) {
        for (let i = 0; i < s.length; i++) {
          for (let j = i + 1; j <= s.length; j++) {
            const after = paper.slice(0, i) + c.repeat(j - i) + paper.slice(j);
            if (!seen.has(after)) next.add(after);
            seen.add(after);
          }
        }
      }
    }
    layer = next;
  }
}

test("examples", () => {
  equal(strangePrinter("aaabbb"), 2);
  equal(strangePrinter("aba"), 2);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 200; round++) {
    const s = r.string(r.pick(["ab", "abc"]), r.int(1, 6));
    equal(strangePrinter(s), brute(s), s);
  }
});

test("large", () => {
  equal(within(2000, () => strangePrinter("ab".repeat(50))), 51);
  equal(within(2000, () => strangePrinter("a".repeat(100))), 1);
  // Only one letter per gap between copies can be shared, since other pairs would cross.
  equal(within(2000, () => strangePrinter("abcdefghijklmnopqrstuvwxy".repeat(4))), 97);
});
