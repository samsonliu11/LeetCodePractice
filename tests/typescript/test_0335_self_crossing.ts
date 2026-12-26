import test from "node:test";

import { Random, equal, range, tuples, within } from "./helpers.js";
import { isSelfCrossing } from "./solution.js";

function brute(distance: number[]): boolean {
  let [x, y] = [0, 0];
  const visited = new Set(["0,0"]);
  for (const [i, length] of distance.entries()) {
    for (let step = 0; step < length; step++) {
      x += [0, -1, 0, 1][i % 4];
      y += [1, 0, -1, 0][i % 4];
      if (visited.has(`${x},${y}`)) return true;
      visited.add(`${x},${y}`);
    }
  }
  return false;
}

test("examples", () => {
  equal(isSelfCrossing([2, 1, 1, 2]), true);
  equal(isSelfCrossing([1, 2, 3, 4]), false);
  equal(isSelfCrossing([1, 1, 1, 2, 1]), true);
});

test("all short paths", () => {
  for (let n = 1; n <= 6; n++) for (const distance of tuples(range(4, 1), n)) equal(isSelfCrossing(distance), brute(distance), distance);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 5000; round++) {
    // Mostly growing, then shrinking moves, so that crossings happen late.
    const n = r.int(4, 12);
    const peak = r.int(0, n);
    const distance = range(n).map((i) => Math.max(1, 1 + Math.min(i, 2 * peak - i) + r.int(-1, 1)));
    equal(isSelfCrossing(distance), brute(distance), distance);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => isSelfCrossing(range(n, 1))), false);
  equal(within(2000, () => isSelfCrossing(range(n, 1).reverse())), false);
  equal(within(2000, () => isSelfCrossing([...range(n - 1, 1), n])), false);
  equal(within(2000, () => isSelfCrossing([...range(n - 2, 1), n - 4, n])), true);
});
