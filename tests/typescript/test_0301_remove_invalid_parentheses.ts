import test from "node:test";

import { Random, equal, ok, sorted, within } from "./helpers.js";
import { removeInvalidParentheses } from "./solution.js";

function brute(s: string): string[] {
  const valid = (text: string): boolean => {
    let previous = "";
    let rest = text.replace(/[a-z]/g, "");
    while (rest !== previous) [previous, rest] = [rest, rest.replace("()", "")];
    return rest === "";
  };
  let level = new Set([s]);
  for (;;) {
    const found = [...level].filter(valid);
    if (found.length) return found;
    const next = new Set<string>();
    for (const text of level) {
      for (let i = 0; i < text.length; i++) if (/[()]/.test(text[i])) next.add(text.slice(0, i) + text.slice(i + 1));
    }
    level = next;
  }
}

test("examples", () => {
  equal(sorted(removeInvalidParentheses("()())()")), sorted(["(())()", "()()()"]));
  equal(sorted(removeInvalidParentheses("(a)())()")), sorted(["(a())()", "(a)()()"]));
  equal(sorted(removeInvalidParentheses(")(")), sorted([""]));
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const s = r.string("(()))a", r.int(1, 10));
    equal(sorted(removeInvalidParentheses(s)), sorted(brute(s)), s);
  }
});

test("largest inputs", () => {
  within(2000, () => {
    equal(removeInvalidParentheses("(".repeat(20) + "abcde"), ["abcde"]);
    equal(removeInvalidParentheses(")a".repeat(5) + "(b".repeat(5)), ["aaaaabbbbb"]);
    const results = removeInvalidParentheses("())".repeat(6) + "((xyzab");
    equal(new Set(results).size, results.length);
    ok(results.every((text) => text.length === 17));
  });
});
