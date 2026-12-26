import test from "node:test";

import { Random, equal, range, tuples, within } from "./helpers.js";
import { minimumTimeRequired } from "./solution.js";

function brute(jobs: number[], k: number): number {
  return [...tuples(range(k), jobs.length)].reduce((best, assignment) => {
    const times = Array<number>(k).fill(0);
    assignment.forEach((worker, i) => (times[worker] += jobs[i]));
    return Math.min(best, Math.max(...times));
  }, Infinity);
}

test("examples", () => {
  equal(minimumTimeRequired([3, 2, 3], 3), 3);
  equal(minimumTimeRequired([1, 2, 4, 7, 8], 2), 11);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const jobs = r.ints(r.int(1, 6), 1, r.pick([4, 20, 10000000]));
    const k = r.int(1, Math.min(4, jobs.length));
    equal(minimumTimeRequired(jobs, k), brute(jobs, k), [jobs, k]);
  }
});

test("large", () => {
  equal(within(2000, () => minimumTimeRequired(Array(12).fill(1e7), 1)), 1.2e8);
  equal(within(2000, () => minimumTimeRequired(Array(12).fill(1e7), 5)), 3e7);
  equal(within(2000, () => minimumTimeRequired(range(12, 9999989), 6)), 9999989 * 2 + 11);
  equal(within(2000, () => minimumTimeRequired(range(12, 1), 12)), 12);
});
