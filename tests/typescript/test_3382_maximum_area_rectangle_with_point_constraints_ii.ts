import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { maxRectangleArea } from "./solution.js";

test("examples", () => {
  equal(maxRectangleArea([1, 1, 3, 3], [1, 3, 1, 3]), 4);
  equal(maxRectangleArea([1, 1, 3, 3, 2], [1, 3, 1, 3, 2]), -1);
  equal(maxRectangleArea([1, 1, 3, 3, 1, 3], [1, 3, 1, 3, 2, 2]), 2);
});

test("random", () => {
  const r = new Random();
  let found = 0;
  for (let round = 0; round < 3000; round++) {
    const size = r.int(2, 6);
    const points = range(size * size).filter(() => r.bool(r.pick([0.3, 0.6]))).map((cell) => [Math.floor(cell / size), cell % size]);
    if (points.length === 0) continue;
    r.shuffle(points);
    let best = -1;
    for (const [a, b] of points) {
      for (const [c, d] of points) {
        if (a >= c || b >= d) continue;
        const inside = points.filter(([x, y]) => a <= x && x <= c && b <= y && y <= d);
        const corners = inside.filter(([x, y]) => (x === a || x === c) && (y === b || y === d));
        if (inside.length === 4 && corners.length === 4) best = Math.max(best, (c - a) * (d - b));
      }
    }
    if (best > 0) found++;
    equal(maxRectangleArea(points.map(([x]) => x), points.map(([, y]) => y)), best, points);
  }
  ok(found > 500, found);
});

test("large", () => {
  const n = 200000;
  const half = n / 2;
  const xs = range(n).map((i) => (i < half ? 0 : 80000000));
  equal(within(2000, () => maxRectangleArea(xs, range(n).map((i) => (i % half) * 800))), 80000000 * 800);
  equal(within(2000, () => maxRectangleArea(range(n), range(n))), -1);
  equal(maxRectangleArea([0, 0, 80000000, 80000000], [0, 80000000, 0, 80000000]), 6.4e15);
});
