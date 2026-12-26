import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { fallingSquares } from "./solution.js";

test("examples", () => {
  equal(fallingSquares([[1, 2], [2, 3], [6, 1]]), [2, 5, 5]);
  equal(fallingSquares([[100, 100], [200, 100]]), [100, 100]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const positions = range(r.int(1, 10)).map(() => [r.int(1, 15), r.int(1, 6)]);
    const ground = Array<number>(30).fill(0);
    const expected = positions.map(([left, side]) => {
      const top = Math.max(...ground.slice(left, left + side)) + side;
      ground.fill(top, left, left + side);
      return Math.max(...ground);
    });
    equal(fallingSquares(positions), expected, positions);
  }
});

test("large", () => {
  const tower = range(1000).map((i) => [1e8 - i, 1e6]);
  equal(within(2000, () => fallingSquares(tower))[999], 1e9);
});
