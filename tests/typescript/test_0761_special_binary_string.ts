import test from "node:test";

import { equal, tuples } from "./helpers.js";
import { makeLargestSpecial } from "./solution.js";

function special(s: string): boolean {
  let balance = 0;
  for (const c of s) if ((balance += c === "1" ? 1 : -1) < 0) return false;
  return balance === 0 && s.length > 0;
}

function brute(s: string): string {
  const seen = new Set([s]);
  for (const text of seen) {
    for (let a = 0; a < text.length; a++) {
      for (let b = a + 2; b < text.length; b += 2) {
        if (!special(text.slice(a, b))) continue;
        for (let c = b + 2; c <= text.length; c += 2) {
          if (special(text.slice(b, c))) {
            seen.add(text.slice(0, a) + text.slice(b, c) + text.slice(a, b) + text.slice(c));
          }
        }
      }
    }
  }
  return [...seen].reduce((best, text) => (text > best ? text : best));
}

test("examples", () => {
  equal(makeLargestSpecial("11011000"), "11100100");
  equal(makeLargestSpecial("10"), "10");
});

test("every special string up to length 10", () => {
  for (let length = 2; length <= 10; length += 2) {
    for (const bits of tuples(["0", "1"], length)) {
      const s = bits.join("");
      if (special(s)) equal(makeLargestSpecial(s), brute(s), s);
    }
  }
});

test("longest inputs", () => {
  equal(makeLargestSpecial("1".repeat(25) + "0".repeat(25)), "1".repeat(25) + "0".repeat(25));
  equal(makeLargestSpecial("10".repeat(21) + "11110000"), "11110000" + "10".repeat(21));
});
