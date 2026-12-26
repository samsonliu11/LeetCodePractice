import test from "node:test";

import { equal, within } from "./helpers.js";
import { reachingPoints } from "./solution.js";

test("examples", () => {
  equal(reachingPoints(1, 1, 3, 5), true);
  equal(reachingPoints(1, 1, 2, 2), false);
  equal(reachingPoints(1, 1, 1, 1), true);
});

test("all small points", () => {
  const limit = 14;
  for (let sx = 1; sx <= limit; sx++) {
    for (let sy = 1; sy <= limit; sy++) {
      const reached = new Set([sx * 100 + sy]);
      for (const point of reached) {
        const [x, y] = [Math.floor(point / 100), point % 100];
        if (x + y <= limit) reached.add((x + y) * 100 + y).add(x * 100 + x + y);
      }
      for (let tx = 1; tx <= limit; tx++) {
        for (let ty = 1; ty <= limit; ty++) equal(reachingPoints(sx, sy, tx, ty), reached.has(tx * 100 + ty), [sx, sy, tx, ty]);
      }
    }
  }
});

test("large", () => {
  equal(within(2000, () => reachingPoints(1, 1, 1e9, 1)), true);
  equal(within(2000, () => reachingPoints(1, 1, 1e9, 999999999)), true);
  equal(within(2000, () => reachingPoints(2, 2, 1e9, 999999999)), false);
  equal(within(2000, () => reachingPoints(3, 7, 1e9, 7)), false);
  equal(within(2000, () => reachingPoints(6, 7, 1e9, 7)), true);
});
