import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { findMaxValueOfEquation } from "./solution.js";

test("examples", () => {
  equal(findMaxValueOfEquation([[1, 3], [2, 0], [5, 10], [6, -10]], 1), 4);
  equal(findMaxValueOfEquation([[0, 0], [3, 0], [9, 2]], 3), 3);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const xs = sorted(r.shuffle(range(30, -15)).slice(0, r.int(2, 10)));
    const points = xs.map((x) => [x, r.int(-20, 20)]);
    const k = r.int(0, 20);
    const values = points.flatMap(([x, y], j) => points.slice(0, j).filter(([a]) => x - a <= k).map(([a, b]) => y + b + x - a));
    if (values.length > 0) equal(findMaxValueOfEquation(points, k), Math.max(...values), [points, k]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => findMaxValueOfEquation(range(n).map((i) => [i, 100000000]), 200000000)), 200000000 + n - 1);
  equal(within(2000, () => findMaxValueOfEquation(range(n).map((i) => [i, -2 * i]), 1)), -1);
});
