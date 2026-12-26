import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { getResults } from "./solution.js";

test("examples", () => {
  equal(getResults([[1, 2], [2, 3, 3], [2, 3, 1], [2, 2, 2]]), [false, true, true]);
  equal(getResults([[1, 7], [2, 7, 6], [1, 2], [2, 7, 5], [2, 7, 6]]), [true, true, false]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const obstacles = new Set<number>();
    const queries: number[][] = [];
    const expected: boolean[] = [];
    for (let i = r.int(1, 15); i > 0; i--) {
      const x = r.int(1, 15);
      if (r.bool() && !obstacles.has(x)) {
        obstacles.add(x);
        queries.push([1, x]);
        continue;
      }
      const size = r.int(1, 15);
      queries.push([2, x, size]);
      expected.push(range(Math.max(0, x - size + 1)).some((start) => range(size - 1, start + 1).every((at) => !obstacles.has(at))));
    }
    equal(getResults(queries), expected, queries);
  }
});

test("large", () => {
  const queries = [...range(50000, 1).map((x) => [1, x]), ...range(100000).map((i) => [2, 50000, 1 + (i % 2)])];
  equal(within(2000, () => getResults(queries)), range(100000).map((i) => i % 2 === 0));
  const reversed = range(50000).flatMap((i) => [[1, 50000 - i], [2, 50000, 49999 - i]]);
  equal(within(2000, () => getResults(reversed)).every(Boolean), true);
});
