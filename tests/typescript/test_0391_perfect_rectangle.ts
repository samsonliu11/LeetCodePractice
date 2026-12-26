import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { isRectangleCover } from "./solution.js";

function brute(rectangles: number[][]): boolean {
  const cells = new Set<string>();
  let area = 0;
  for (const [x, y, a, b] of rectangles) {
    area += (a - x) * (b - y);
    for (let i = x; i < a; i++) for (let j = y; j < b; j++) cells.add(`${i},${j}`);
  }
  const side = (i: number, pick: (...values: number[]) => number): number => pick(...rectangles.map((rectangle) => rectangle[i]));
  const box = (side(2, Math.max) - side(0, Math.min)) * (side(3, Math.max) - side(1, Math.min));
  return cells.size === area && area === box;
}

test("examples", () => {
  equal(isRectangleCover([[1, 1, 3, 3], [3, 1, 4, 2], [3, 2, 4, 4], [1, 3, 2, 4], [2, 3, 3, 4]]), true);
  equal(isRectangleCover([[1, 1, 2, 3], [1, 3, 2, 4], [3, 1, 4, 2], [3, 2, 4, 4]]), false);
  equal(isRectangleCover([[1, 1, 3, 3], [3, 1, 4, 2], [1, 3, 2, 4], [2, 2, 4, 4]]), false);
});

test("random", () => {
  const r = new Random();
  let covers = 0;
  for (let round = 0; round < 3000; round++) {
    let rectangles = [[-3, -2, r.int(-1, 4), r.int(0, 4)]];
    for (let i = r.int(0, 6); i > 0; i--) {
      const at = r.int(0, rectangles.length - 1);
      const [x, y, a, b] = rectangles[at];
      const vertical = r.bool();
      if (vertical ? a - x < 2 : b - y < 2) continue;
      const cut = vertical ? r.int(x + 1, a - 1) : r.int(y + 1, b - 1);
      rectangles = rectangles.toSpliced(at, 1, ...(vertical ? [[x, y, cut, b], [cut, y, a, b]] : [[x, y, a, cut], [x, cut, a, b]]));
    }
    if (r.bool()) {
      const at = r.int(0, rectangles.length - 1);
      const [x, y, a, b] = r.pick(rectangles);
      rectangles[at] = r.pick([[x, y, a, b], [x, y, a + 1, b], [x + 1, y, a + 1, b], [x, y - 1, a, b - 1]]);
    }
    const expected = brute(rectangles);
    if (expected) covers++;
    equal(isRectangleCover(rectangles), expected, rectangles);
  }
  ok(covers > 500 && covers < 2500, covers);
});

test("large", () => {
  const strips = range(20000).map((i) => [-100000 + 10 * i, -100000, -99990 + 10 * i, 100000]);
  equal(within(2000, () => isRectangleCover(strips)), true);
  equal(within(2000, () => isRectangleCover(strips.with(7, [-99930, -100000, -99920, 99999]))), false);
});
