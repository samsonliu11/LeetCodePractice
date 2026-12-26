import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { numPoints } from "./solution.js";

// Counts for boards whose border passes through two darts, with a tolerance.
function brute(darts: number[][], r: number): number {
  let best = 1;
  for (const [ax, ay] of darts) {
    for (const [bx, by] of darts) {
      const distance = Math.hypot(bx - ax, by - ay);
      if (distance === 0 || distance > 2 * r) continue;
      const angle = Math.atan2(by - ay, bx - ax) + Math.acos(distance / 2 / r);
      const [x, y] = [ax + r * Math.cos(angle), ay + r * Math.sin(angle)];
      best = Math.max(best, darts.filter(([px, py]) => Math.hypot(px - x, py - y) <= r + 1e-7).length);
    }
  }
  return best;
}

test("examples", () => {
  equal(numPoints([[-2, 0], [2, 0], [0, 2], [0, -2]], 2), 4);
  equal(numPoints([[-3, 0], [3, 0], [2, 6], [5, 4], [0, 9], [7, 8]], 5), 5);
});

test("random", () => {
  const random = new Random();
  for (let round = 0; round < 2000; round++) {
    const limit = random.pick([2, 5, 10]);
    const cells = new Set(range(random.int(1, 10)).map(() => random.int(0, 2 * limit) * 100 + random.int(0, 2 * limit)));
    const darts = [...cells].map((cell) => [Math.floor(cell / 100) - limit, (cell % 100) - limit]);
    const r = random.int(1, 7);
    equal(numPoints(darts, r), brute(darts, r), [darts, r]);
  }
});

test("large", () => {
  // Twelve lattice points of the circle x^2 + y^2 = 5000^2, far away from the origin, and many outside.
  const circle = [[3000, 4000], [1400, 4800], [0, 5000], [5000, 0], [4000, 3000], [4800, 1400]].flatMap(([x, y]) => [[x, y], [-x, -y]]);
  const darts = [...circle, ...range(88).map((i) => [10000 - i, -10000])];
  equal(within(2000, () => numPoints(circle.map(([x, y]) => [x + 5000, y + 5000]), 5000)), 12);
  equal(within(2000, () => numPoints(darts, 5000)), 88);
  equal(within(2000, () => numPoints(circle, 4999)) < 12, true);
});
