import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { visiblePoints } from "./solution.js";

test("examples", () => {
  equal(visiblePoints([[2, 1], [2, 2], [3, 3]], 90, [1, 1]), 3);
  equal(visiblePoints([[2, 1], [2, 2], [3, 4], [1, 1]], 90, [1, 1]), 4);
  equal(visiblePoints([[1, 0], [2, 1]], 13, [1, 1]), 1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const size = r.pick([2, 4, 100]);
    const points = range(r.int(1, 10)).map(() => r.ints(2, 0, size));
    const location = r.ints(2, 0, size);
    const angle = r.pick([0, 45, 90, 135, 180, 270, r.int(0, 359)]);
    const degrees = (from: number[], to: number[]): number => {
      const [ax, ay, bx, by] = [from[0] - location[0], from[1] - location[1], to[0] - location[0], to[1] - location[1]];
      return ((Math.atan2(ax * by - ay * bx, ax * bx + ay * by) * 180) / Math.PI + 360) % 360;
    };
    const here = points.filter((point) => point.join() === location.join()).length;
    const others = points.filter((point) => point.join() !== location.join());
    const best = Math.max(0, ...others.map((from) => others.filter((to) => degrees(from, to) <= angle + 1e-9).length));
    equal(visiblePoints(points, angle, location), here + best, [points, angle, location]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => visiblePoints(Array(n).fill([1, 1]), 0, [1, 1])), n);
  const around = range(n).map((i) => [[2, 1], [1, 2], [0, 1], [1, 0]][i % 4]);
  equal(within(2000, () => visiblePoints(around, 270, [1, 1])), n);
  equal(within(2000, () => visiblePoints(around, 269, [1, 1])), (n / 4) * 3);
});
