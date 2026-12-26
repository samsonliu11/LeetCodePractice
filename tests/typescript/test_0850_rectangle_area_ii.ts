import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { rectangleArea } from "./solution.js";

test("examples", () => {
  equal(rectangleArea([[0, 0, 2, 2], [1, 0, 2, 3], [1, 0, 3, 1]]), 6);
  equal(rectangleArea([[0, 0, 1000000000, 1000000000]]), 49);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const rectangles = range(r.int(1, 8)).map(() => {
      const [x, y] = r.ints(2, 0, 8);
      return [x, y, x + r.int(1, 5), y + r.int(1, 5)];
    });
    const cells = new Set<number>();
    for (const [x, y, a, b] of rectangles) for (let i = x; i < a; i++) for (let j = y; j < b; j++) cells.add(100 * i + j);
    equal(rectangleArea(rectangles), cells.size, rectangles);
  }
});

test("large", () => {
  const cross = range(200).map((i) => (i % 2 ? [0, 5000000 * i, 1e9, 5000000 * i + 3] : [5000000 * i, 0, 5000000 * i + 7, 1e9]));
  const [wide, high] = [300n, 700n];
  const exact = (wide + high) * 10n ** 9n - wide * high;
  equal(within(2000, () => rectangleArea(cross)), Number(exact % 1000000007n));
  equal(within(2000, () => rectangleArea(range(200).map((i) => [i, i, 1e9, 1e9]))), 49);
});
