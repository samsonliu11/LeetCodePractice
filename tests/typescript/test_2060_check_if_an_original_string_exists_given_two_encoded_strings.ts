import test from "node:test";

import { Random, equal, ok, within } from "./helpers.js";
import { possiblyEquals } from "./solution.js";

// Every reading of an encoded string, with "?" for each abbreviated letter.
function readings(s: string): string[] {
  if (s === "") return [""];
  if (!/\d/.test(s[0])) return readings(s.slice(1)).map((rest) => s[0] + rest);
  const all: string[] = [];
  for (let k = 1; k <= s.length && /\d/.test(s[k - 1]); k++) {
    for (const rest of readings(s.slice(k))) all.push("?".repeat(Number(s.slice(0, k))) + rest);
  }
  return all;
}

function brute(s1: string, s2: string): boolean {
  const right = readings(s2);
  return readings(s1).some((a) => right.some((b) =>
    a.length === b.length && [...a].every((c, i) => c === b[i] || c === "?" || b[i] === "?")));
}

test("examples", () => {
  equal(possiblyEquals("internationalization", "i18n"), true);
  equal(possiblyEquals("l123e", "44"), true);
  equal(possiblyEquals("a5b", "c5b"), false);
});

test("random against all readings", () => {
  const r = new Random();
  let positive = 0;
  for (let round = 0; round < 6000; round++) {
    const make = (): string => r.string("aab1123", r.int(1, 7)).replace(/(\d{2})\d+/g, "$1");
    const [s1, s2] = [make(), make()];
    const expected = brute(s1, s2);
    if (expected) positive++;
    equal(possiblyEquals(s1, s2), expected, [s1, s2]);
  }
  ok(positive > 500);
});

test("large", () => {
  within(1500, () => {
    equal(possiblyEquals("999a".repeat(10), "999a".repeat(9) + "999b"), false);
    equal(possiblyEquals("123a".repeat(10), "123a".repeat(10)), true);
    equal(possiblyEquals("a".repeat(40), "31a8"), true);
    equal(possiblyEquals("111x222y333z444w".repeat(2), "444w333z222y111x".repeat(2)), false);
  });
});
