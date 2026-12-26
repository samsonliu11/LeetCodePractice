import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { getSkyline } from "./solution.js";

test("examples", () => {
  equal(getSkyline([[2, 9, 10], [3, 7, 15], [5, 12, 12], [15, 20, 10], [19, 24, 8]]), [[2, 10], [3, 15], [7, 12], [12, 0], [15, 10], [20, 8], [24, 0]]);
  equal(getSkyline([[0, 2, 3], [2, 5, 3]]), [[0, 3], [5, 0]]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const buildings = range(r.int(1, 8)).map(() => {
      const left = r.int(0, 12);
      return [left, left + r.int(1, 6), r.int(1, 5)];
    }).sort((a, b) => a[0] - b[0]);
    const heights = range(20).map((x) => Math.max(0, ...buildings.filter(([a, b]) => a <= x && x < b).map(([, , h]) => h)));
    const expected = heights.flatMap((height, x) => (height !== (heights[x - 1] ?? 0) ? [[x, height]] : []));
    equal(getSkyline(buildings), expected, buildings);
  }
});

test("large", () => {
  const n = 10000;
  const top = 2 ** 31 - 1;
  const nested = range(n).map((i) => [i, top - i, i + 1]);
  equal(within(2000, () => getSkyline(nested)), [...nested.map(([x, , h]) => [x, h]), ...range(n).map((i) => [top - n + 1 + i, n - 1 - i])]);
  equal(getSkyline([[0, top, top]]), [[0, top], [top, 0]]);
});
