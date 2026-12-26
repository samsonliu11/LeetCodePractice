import test from "node:test";

import { equal, permutations, range } from "./helpers.js";
import { countOrders } from "./solution.js";

test("examples", () => {
  equal(countOrders(1), 1);
  equal(countOrders(2), 6);
  equal(countOrders(3), 90);
});

test("small counts", () => {
  for (let n = 1; n <= 4; n++) {
    let count = 0;
    for (const order of permutations(range(2 * n))) {
      if (range(n).every((i) => order.indexOf(2 * i) < order.indexOf(2 * i + 1))) count++;
    }
    equal(countOrders(n), count, n);
  }
});

test("large", () => {
  const exact = range(1000, 1).reduce((product, i) => product * BigInt(i), 1n) / 2n ** 500n;
  equal(countOrders(500), Number(exact % 1000000007n));
});
