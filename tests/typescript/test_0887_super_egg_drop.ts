import test from "node:test";

import { equal, range, within } from "./helpers.js";
import { superEggDrop } from "./solution.js";

test("examples", () => {
  equal(superEggDrop(1, 2), 2);
  equal(superEggDrop(2, 6), 3);
  equal(superEggDrop(3, 14), 4);
});

test("all small inputs", () => {
  const moves = range(7).map(() => Array<number>(41).fill(0));
  for (let n = 1; n <= 40; n++) {
    moves[0][n] = Infinity;
    for (let k = 1; k <= 6; k++) {
      moves[k][n] = 1 + Math.min(...range(n, 1).map((x) => Math.max(moves[k - 1][x - 1], moves[k][n - x])));
      equal(superEggDrop(k, n), moves[k][n], [k, n]);
    }
  }
});

test("large", () => {
  equal(within(2000, () => superEggDrop(1, 10000)), 10000);
  equal(superEggDrop(100, 10000), 14);
  equal(superEggDrop(2, 10000), 141);
});
