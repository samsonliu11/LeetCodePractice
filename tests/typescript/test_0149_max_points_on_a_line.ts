import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { maxPoints } from "./solution.js";

function brute(points: number[][]): number {
  let best = Math.min(points.length, 2);
  for (const [ax, ay] of points) {
    for (const [bx, by] of points) {
      if (ax === bx && ay === by) continue;
      best = Math.max(best, points.filter(([x, y]) => (bx - ax) * (y - ay) === (by - ay) * (x - ax)).length);
    }
  }
  return best;
}

test("examples", () => {
  equal(maxPoints([[1, 1], [2, 2], [3, 3]]), 3);
  equal(maxPoints([[1, 1], [3, 2], [5, 3], [4, 1], [2, 3], [1, 4]]), 4);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const limit = r.pick([2, 4, 10000]);
    const unique = new Map(range(r.int(1, 12)).map(() => [r.int(-limit, limit), r.int(-limit, limit)]).map((p) => [p.join(), p]));
    const points = [...unique.values()];
    equal(maxPoints(points), brute(points), points);
  }
});

test("large", () => {
  equal(within(2000, () => maxPoints(range(300).map((i) => [10000 - 60 * i, -10000 + 66 * i]))), 300);
  equal(within(2000, () => maxPoints(range(300).map((i) => [i, i * i % 9973]))) < 10, true);
  // Slopes 9999 / 10000 and 9998 / 9999 differ by only 10^-8.
  equal(maxPoints([[0, 0], [10000, 9999], [9999, 9998]]), 2);
});
