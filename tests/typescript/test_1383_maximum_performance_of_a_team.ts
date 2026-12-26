import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { maxPerformance } from "./solution.js";

function brute(n: number, speed: number[], efficiency: number[], k: number): number {
  let best = 0n;
  for (let mask = 1; mask < 1 << n; mask++) {
    const team = range(n).filter((i) => (mask >> i) & 1);
    if (team.length > k) continue;
    const performance = BigInt(team.reduce((sum, i) => sum + speed[i], 0)) * BigInt(Math.min(...team.map((i) => efficiency[i])));
    if (performance > best) best = performance;
  }
  return Number(best % 1000000007n);
}

test("examples", () => {
  equal(maxPerformance(6, [2, 10, 3, 1, 5, 8], [5, 4, 3, 9, 7, 2], 2), 60);
  equal(maxPerformance(6, [2, 10, 3, 1, 5, 8], [5, 4, 3, 9, 7, 2], 3), 68);
  equal(maxPerformance(6, [2, 10, 3, 1, 5, 8], [5, 4, 3, 9, 7, 2], 4), 72);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 8);
    const speed = r.ints(n, 1, r.pick([5, 100000]));
    const efficiency = r.ints(n, 1, r.pick([5, 100000000]));
    const k = r.int(1, n);
    equal(maxPerformance(n, speed, efficiency, k), brute(n, speed, efficiency, k), [speed, efficiency, k]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => maxPerformance(n, Array(n).fill(1e5), Array(n).fill(1e8), n)), Number(10n ** 18n % 1000000007n));
  // Consecutive products differ by less than the spacing of doubles near 10^18.
  const speed = Array<number>(n).fill(1e5).fill(99999, n - 1);
  equal(maxPerformance(n, speed, Array(n).fill(99999999), n), Number((9999999999n * 99999999n) % 1000000007n));
});
