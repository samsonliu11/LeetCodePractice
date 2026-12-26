import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { minInterval } from "./solution.js";

test("examples", () => {
  equal(minInterval([[1, 4], [2, 4], [3, 6], [4, 4]], [2, 3, 4, 5]), [3, 3, 1, 4]);
  equal(minInterval([[2, 3], [2, 5], [1, 8], [20, 25]], [2, 19, 5, 22]), [2, -1, 4, 6]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const intervals = range(r.int(1, 8)).map(() => sorted(r.ints(2, 1, 15)));
    const queries = r.ints(r.int(1, 10), 1, 16);
    const expected = queries.map((query) => {
      const sizes = intervals.filter(([left, right]) => left <= query && query <= right).map(([left, right]) => right - left + 1);
      return sizes.length ? Math.min(...sizes) : -1;
    });
    equal(minInterval(intervals, queries), expected, [intervals, queries]);
  }
});

test("large", () => {
  const n = 100000;
  const nested = range(n).map((i) => [5000000 - i, 5000000 + i]);
  equal(within(2000, () => minInterval(nested, range(n).map((i) => 5000000 - i))), range(n).map((i) => 2 * i + 1));
  equal(within(2000, () => minInterval(nested, Array(n).fill(10000000))), Array(n).fill(-1));
});
