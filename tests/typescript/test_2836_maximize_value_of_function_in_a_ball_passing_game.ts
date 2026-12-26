import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { getMaxFunctionValue } from "./solution.js";

test("examples", () => {
  equal(getMaxFunctionValue([2, 0, 1], 4), 6);
  equal(getMaxFunctionValue([1, 1, 1, 2, 3], 3), 10);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const n = r.int(1, 10);
    const receiver = r.ints(n, 0, n - 1);
    const k = r.int(1, 40);
    const scores = range(n).map((player) => {
      let total = player;
      for (let pass = 0; pass < k; pass++) total += player = receiver[player];
      return total;
    });
    equal(getMaxFunctionValue(receiver, k), Math.max(...scores), [receiver, k]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => getMaxFunctionValue(Array(n).fill(n - 1), 1e10)), (n - 1) * (1e10 + 1));
  // One cycle through everybody: 10^5 full rounds plus the best starting player.
  const rounds = 1e10 / n;
  equal(within(2000, () => getMaxFunctionValue(range(n).map((v) => (v + 1) % n), 1e10)), rounds * ((n * (n - 1)) / 2) + n - 1);
});
