import test from "node:test";

import { Random, equal, ok, within } from "./helpers.js";
import { findGoodStrings } from "./solution.js";

const decode = (value: number, n: number): string =>
  value.toString(26).padStart(n, "0").replace(/./g, (c) => String.fromCharCode(97 + parseInt(c, 26)));

test("examples", () => {
  equal(findGoodStrings(2, "aa", "da", "b"), 51);
  equal(findGoodStrings(8, "leetcode", "leetgoes", "leet"), 0);
  equal(findGoodStrings(2, "gx", "gz", "x"), 2);
});

test("random against enumeration", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const n = r.int(1, 4);
    const top = 26 ** n - 1;
    const low = r.int(0, top);
    const high = Math.min(top, low + r.int(0, 3000));
    const [s1, s2] = [decode(low, n), decode(high, n)];
    const evil = r.bool() ? r.string("abz", r.int(1, 3)) : s2.slice(r.int(0, n - 1));
    let expected = 0;
    for (let value = low; value <= high; value++) if (!decode(value, n).includes(evil)) expected++;
    equal(findGoodStrings(n, s1, s2, evil), expected, [s1, s2, evil]);
  }
});

test("large", () => {
  // Strings over 26 letters without "aa": g(n) = 25 (g(n - 1) + g(n - 2)).
  let [a, b] = [1n, 26n];
  for (let i = 1; i < 500; i++) [a, b] = [b, (25n * (a + b)) % 1000000007n];
  equal(within(400, () => findGoodStrings(500, "a".repeat(500), "z".repeat(500), "aa")), Number(b));
  ok(within(800, () => findGoodStrings(500, "a".repeat(500), "z".repeat(500), "ab".repeat(25))) < 1e9 + 7);
});
