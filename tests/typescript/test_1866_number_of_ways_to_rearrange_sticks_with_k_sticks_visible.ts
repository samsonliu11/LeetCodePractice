import test from "node:test";

import { equal, permutations, range, within } from "./helpers.js";
import { rearrangeSticks } from "./solution.js";

test("examples", () => {
  equal(rearrangeSticks(3, 2), 3);
  equal(rearrangeSticks(5, 5), 1);
  equal(rearrangeSticks(20, 11), 647427950);
});

test("small counts", () => {
  for (let n = 1; n <= 7; n++) {
    const counts = Array<number>(n + 1).fill(0);
    for (const order of permutations(range(n))) counts[order.filter((stick, i) => order.slice(0, i).every((other) => other < stick)).length]++;
    for (let k = 1; k <= n; k++) equal(rearrangeSticks(n, k), counts[k], [n, k]);
  }
});

test("large", () => {
  const factorial = range(999, 1).reduce((product, x) => (product * BigInt(x)) % 1000000007n, 1n);
  equal(within(2000, () => rearrangeSticks(1000, 1)), Number(factorial));
  equal(within(2000, () => rearrangeSticks(1000, 999)), 499500);
  equal(within(2000, () => rearrangeSticks(1000, 1000)), 1);
});
