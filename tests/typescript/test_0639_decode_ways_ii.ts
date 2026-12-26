import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { numDecodings } from "./solution.js";

function brute(s: string): number {
  const star = s.indexOf("*");
  if (star >= 0) {
    let total = 0;
    for (let digit = 1; digit <= 9; digit++) total += brute(s.slice(0, star) + digit + s.slice(star + 1));
    return total;
  }
  if (s === "") return 1;
  let total = 0;
  for (const size of [1, 2]) {
    if (size <= s.length && s[0] !== "0" && Number(s.slice(0, size)) <= 26) total += brute(s.slice(size));
  }
  return total;
}

test("examples", () => {
  equal(numDecodings("*"), 9);
  equal(numDecodings("1*"), 18);
  equal(numDecodings("2*"), 15);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const s = r.string("0126789**", r.int(1, 5));
    equal(numDecodings(s), brute(s), s);
  }
});

test("large", () => {
  // The all-star count follows f(n) = 9 f(n - 1) + 15 f(n - 2).
  let [a, b] = [1n, 9n];
  for (let i = 1; i < 100000; i++) [a, b] = [b, (9n * b + 15n * a) % 1000000007n];
  equal(within(200, () => numDecodings("*".repeat(100000))), Number(b));
  equal(numDecodings("30" + "*".repeat(1000)), 0);
});
