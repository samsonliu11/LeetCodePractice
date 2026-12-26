import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { numberOfWays } from "./solution.js";

const MOD = 1000000007n;

// Tracks the number of ways to stand at each rotation offset.
function brute(s: string, t: string, k: number): number {
  const n = s.length;
  let ways = range(n).map((i): bigint => (i === 0 ? 1n : 0n));
  for (let step = 0; step < k; step++) {
    const total = ways.reduce((a, b) => a + b, 0n);
    ways = ways.map((own) => total - own);
  }
  const reached = range(n).filter((i) => s.slice(i) + s.slice(0, i) === t);
  return Number(reached.reduce((sum, i) => sum + ways[i], 0n) % MOD);
}

test("examples", () => {
  equal(numberOfWays("abcd", "cdab", 2), 2);
  equal(numberOfWays("ababab", "ababab", 1), 2);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const n = r.int(2, 8);
    const s = r.bool(0.3) ? r.string("ab", 2).repeat(4).slice(0, n) : r.string("ab", n);
    const cut = r.int(0, n - 1);
    const t = r.bool(0.8) ? s.slice(cut) + s.slice(0, cut) : r.string("ab", n);
    const k = r.int(1, 30);
    equal(numberOfWays(s, t, k), brute(s, t, k), [s, t, k]);
  }
});

test("large exponents and lengths", () => {
  // With n = 2 the shift alternates, so an odd number of steps never returns to the start.
  equal(numberOfWays("ab", "ab", 1e15), 1);
  equal(numberOfWays("ab", "ab", 1e15 - 1), 0);
  equal(numberOfWays("ab", "ba", 1e15 - 1), 1);
  const same = "a".repeat(500000);
  // Every step sequence works: (n - 1)^k.
  let expected = 1n;
  for (const bit of (10n ** 15n).toString(2)) {
    expected = (expected * expected) % MOD;
    if (bit === "1") expected = (expected * 499999n) % MOD;
  }
  equal(within(500, () => numberOfWays(same, same, 1e15)), Number(expected));
  equal(within(500, () => numberOfWays("a".repeat(499999) + "b", same, 7)), 0);
});
