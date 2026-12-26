import test from "node:test";

import { Random, equal } from "./helpers.js";
import { strongPasswordChecker } from "./solution.js";

// Shortest edit script into the automaton of strong passwords.
function editDistance(password: string): number {
  const symbols = [...new Set([...password, ..."yzYZ89"])];
  const kinds = symbols.map((c) => (/[a-z]/.test(c) ? 1 : /[A-Z]/.test(c) ? 2 : /[0-9]/.test(c) ? 4 : 0));
  const width = 8 * symbols.length * 2;
  const blank = (): Int32Array[] => Array.from({ length: 22 }, () => new Int32Array(width + 1).fill(1000));
  // Index: mask, last symbol, run length - 1; the final slot is the empty output.
  let layer = blank();
  layer[0][width] = 0;
  const step = (state: number, symbol: number): number => {
    if (state === width) return (kinds[symbol] * symbols.length + symbol) * 2;
    const run = state % 2;
    const last = Math.floor(state / 2) % symbols.length;
    const mask = Math.floor(state / 2 / symbols.length) | kinds[symbol];
    if (last === symbol && run === 1) return -1;
    return (mask * symbols.length + symbol) * 2 + (last === symbol ? 1 : 0);
  };
  for (let i = 0; i <= password.length; i++) {
    const next = blank();
    for (let length = 0; length <= 20; length++) {
      for (let state = 0; state <= width; state++) {
        const cost = layer[length][state];
        if (cost >= 1000) continue;
        if (i < password.length) next[length][state] = Math.min(next[length][state], cost + 1);
        for (let symbol = 0; symbol < symbols.length; symbol++) {
          const to = step(state, symbol);
          if (to < 0) continue;
          layer[length + 1][to] = Math.min(layer[length + 1][to], cost + 1);
          if (i < password.length) {
            const change = symbols[symbol] === password[i] ? 0 : 1;
            next[length + 1][to] = Math.min(next[length + 1][to], cost + change);
          }
        }
      }
    }
    if (i < password.length) layer = next;
  }
  let best = Infinity;
  for (let length = 6; length <= 20; length++) {
    for (let state = 7 * symbols.length * 2; state < width; state++) best = Math.min(best, layer[length][state]);
  }
  return best;
}

test("examples", () => {
  equal(strongPasswordChecker("a"), 5);
  equal(strongPasswordChecker("aA1"), 3);
  equal(strongPasswordChecker("1337C0d3"), 0);
});

test("random against an edit-distance automaton", () => {
  const r = new Random();
  for (let round = 0; round < 150; round++) {
    let password = "";
    const size = r.pick([r.int(1, 8), r.int(18, 26), r.int(20, 40)]);
    while (password.length < size) password += r.pick(r.bool(0.7) ? "aa." : "aB1.").repeat(r.int(1, 7));
    password = password.slice(0, 50);
    equal(strongPasswordChecker(password), editDistance(password), password);
  }
});

test("long runs", () => {
  equal(strongPasswordChecker("a".repeat(50)), 36);
  equal(strongPasswordChecker("aaaaa"), 2);
  equal(strongPasswordChecker("bbaaaaaaaaaaaaaaacccccc"), 8);
});
