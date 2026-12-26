import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { BookMyShow } from "./solution.js";

test("examples", () => {
  const target = new BookMyShow(2, 5);
  equal(target.gather(4, 0), [0, 0]);
  equal(target.gather(2, 0), []);
  equal(target.scatter(5, 1), true);
  equal(target.scatter(5, 1), false);
});

test("random operation sequences", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const [n, m] = [r.int(1, 7), r.int(1, 8)];
    const show = new BookMyShow(n, m);
    const free = Array<number>(n).fill(m);
    for (let i = 0; i < 25; i++) {
      const [k, maxRow] = [r.int(1, 9), r.int(0, n - 1)];
      if (r.bool()) {
        const row = free.findIndex((seats, at) => at <= maxRow && seats >= k);
        equal(show.gather(k, maxRow), row < 0 ? [] : [row, m - free[row]]);
        if (row >= 0) free[row] -= k;
        continue;
      }
      const possible = free.slice(0, maxRow + 1).reduce((a, b) => a + b, 0) >= k;
      equal(show.scatter(k, maxRow), possible);
      for (let row = 0, left = possible ? k : 0; left > 0; row++) {
        const seats = Math.min(left, free[row]);
        free[row] -= seats;
        left -= seats;
      }
    }
  }
});

test("large", () => {
  within(2000, () => {
    const show = new BookMyShow(50000, 1e9);
    // Group sizes differ by one, so rows keep a few free seats and the totals exceed 2^32.
    for (let i = 0; i < 24999; i++) equal(show.gather(999999999, 49999), [i, 0]);
    equal(show.scatter(24999, 24998), true);
    equal(show.scatter(1, 24998), false);
    for (let i = 24999; i < 49998; i++) equal(show.scatter(1e9, 49999), true);
    equal(show.gather(1e9, 49997), []);
    equal(show.gather(1e9, 49999), [49998, 0]);
  });
});
