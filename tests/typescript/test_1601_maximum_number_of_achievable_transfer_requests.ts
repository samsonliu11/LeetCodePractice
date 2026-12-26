import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { maximumRequests } from "./solution.js";

test("examples", () => {
  equal(maximumRequests(5, [[0, 1], [1, 0], [0, 1], [1, 2], [2, 0], [3, 4]]), 5);
  equal(maximumRequests(3, [[0, 0], [1, 2], [2, 1]]), 3);
  equal(maximumRequests(4, [[0, 3], [3, 1], [1, 2], [2, 0]]), 4);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const n = r.int(1, 5);
    const requests = range(r.int(1, 8)).map(() => r.ints(2, 0, n - 1));
    let best = 0;
    for (let mask = 0; mask < 1 << requests.length; mask++) {
      const chosen = requests.filter((_, i) => (mask >> i) & 1);
      const same = sorted(chosen.map(([from]) => from)).join() === sorted(chosen.map(([, to]) => to)).join();
      if (same) best = Math.max(best, chosen.length);
    }
    equal(maximumRequests(n, requests), best, [n, requests]);
  }
});

test("large", () => {
  equal(within(2000, () => maximumRequests(20, range(16).map((i) => [i, i + 1]))), 0);
  equal(within(2000, () => maximumRequests(16, range(16).map((i) => [i, (i + 1) % 16]))), 16);
});
