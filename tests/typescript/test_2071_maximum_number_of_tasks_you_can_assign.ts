import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { maxTaskAssign } from "./solution.js";

function brute(tasks: number[], workers: number[], pills: number, strength: number): number {
  if (workers.length === 0) return 0;
  const [worker, ...others] = workers;
  let best = brute(tasks, others, pills, strength);
  tasks.forEach((task, i) => {
    const rest = tasks.toSpliced(i, 1);
    if (worker >= task) best = Math.max(best, 1 + brute(rest, others, pills, strength));
    else if (pills > 0 && worker + strength >= task) best = Math.max(best, 1 + brute(rest, others, pills - 1, strength));
  });
  return best;
}

test("examples", () => {
  equal(maxTaskAssign([3, 2, 1], [0, 3, 3], 1, 1), 3);
  equal(maxTaskAssign([5, 4], [0, 0, 0], 1, 5), 1);
  equal(maxTaskAssign([10, 15, 30], [0, 10, 10, 10, 10], 3, 10), 2);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const limit = r.pick([4, 12]);
    const tasks = r.ints(r.int(1, 5), 0, limit);
    const workers = r.ints(r.int(1, 5), 0, limit);
    const pills = r.int(0, workers.length);
    const strength = r.int(0, 6);
    equal(maxTaskAssign(tasks, workers, pills, strength), brute(tasks, workers, pills, strength), [tasks, workers, pills, strength]);
  }
});

test("large", () => {
  const n = 50000;
  equal(within(2000, () => maxTaskAssign(Array(n).fill(1e9), Array(n).fill(0), n, 1e9)), n);
  equal(within(2000, () => maxTaskAssign(range(n, 1), range(n), n, 1)), n);
  equal(within(2000, () => maxTaskAssign(range(n, 1), range(n), n - 1, 1)), n - 1);
  equal(within(2000, () => maxTaskAssign(range(n, 1), range(n), 0, 1e9)), n - 1);
  equal(within(2000, () => maxTaskAssign(Array(n).fill(1e9), Array(n).fill(1e9 - 1), 7, 1e9)), 7);
});
