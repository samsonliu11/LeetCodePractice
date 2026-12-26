import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minDifficulty } from "./solution.js";

function brute(jobs: number[], d: number): number {
  if (d === 1) return Math.max(...jobs);
  let best = Infinity;
  for (let i = 1; i <= jobs.length - d + 1; i++) {
    best = Math.min(best, Math.max(...jobs.slice(0, i)) + brute(jobs.slice(i), d - 1));
  }
  return best;
}

test("examples", () => {
  equal(minDifficulty([6, 5, 4, 3, 2, 1], 2), 7);
  equal(minDifficulty([9, 9, 9], 4), -1);
  equal(minDifficulty([1, 1, 1], 3), 3);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const jobs = r.ints(r.int(1, 9), 0, r.pick([3, 1000]));
    const d = r.int(1, 6);
    equal(minDifficulty(jobs, d), d > jobs.length ? -1 : brute(jobs, d), [jobs, d]);
  }
});

test("large", () => {
  equal(within(2000, () => minDifficulty(range(300).map((i) => 1000 - i), 10)), 1000 + 9 * 701 + 36);
  equal(minDifficulty(Array(300).fill(0), 10), 0);
});
