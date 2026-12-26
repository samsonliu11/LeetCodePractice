import test from "node:test";

import { equal, ok, range, within } from "./helpers.js";
import { tilingRectangle } from "./solution.js";

function brute(n: number, m: number): number {
  const full = (1n << BigInt(n * m)) - 1n;
  const place = (covered: bigint): number => {
    if (covered === full) return 0;
    let cell = 0;
    while ((covered >> BigInt(cell)) & 1n) cell++;
    const [row, col] = [Math.floor(cell / m), cell % m];
    let best = Infinity;
    for (let side = 1; row + side <= n && col + side <= m; side++) {
      let square = 0n;
      for (let i = 0; i < side; i++) for (let j = 0; j < side; j++) square |= 1n << BigInt((row + i) * m + col + j);
      if (covered & square) break;
      best = Math.min(best, 1 + place(covered | square));
    }
    return best;
  };
  return place(0n);
}

test("examples", () => {
  equal(tilingRectangle(2, 3), 3);
  equal(tilingRectangle(5, 8), 5);
  equal(tilingRectangle(11, 13), 6);
});

test("small rectangles", () => {
  for (let n = 1; n <= 5; n++) for (let m = 1; m <= 5; m++) equal(tilingRectangle(n, m), brute(n, m), [n, m]);
});

test("never worse than straight cuts", () => {
  const cuts = range(14).map(() => Array<number>(14).fill(Infinity));
  within(2000, () => {
    for (let n = 1; n <= 13; n++) {
      for (let m = 1; m <= 13; m++) {
        if (n === m) cuts[n][m] = 1;
        for (let i = 1; i < n; i++) cuts[n][m] = Math.min(cuts[n][m], cuts[i][m] + cuts[n - i][m]);
        for (let j = 1; j < m; j++) cuts[n][m] = Math.min(cuts[n][m], cuts[n][j] + cuts[n][m - j]);
        const fewest = tilingRectangle(n, m);
        ok(fewest <= cuts[n][m] && fewest === tilingRectangle(m, n), [n, m, fewest]);
      }
    }
  });
  equal(tilingRectangle(12, 13), 7);
});
