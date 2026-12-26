import test from "node:test";

import { equal, range, tuples, within } from "./helpers.js";
import { numOfArrays } from "./solution.js";

test("examples", () => {
  equal(numOfArrays(2, 3, 1), 6);
  equal(numOfArrays(5, 2, 3), 0);
  equal(numOfArrays(9, 1, 1), 1);
});

test("all small inputs", () => {
  for (let n = 1; n <= 5; n++) {
    for (let m = 1; m <= 5; m++) {
      const counts = Array<number>(n + 1).fill(0);
      for (const array of tuples(range(m, 1), n)) counts[array.filter((value, i) => value > Math.max(0, ...array.slice(0, i))).length]++;
      counts.forEach((count, k) => equal(numOfArrays(n, m, k), count, [n, m, k]));
    }
  }
});

test("large", () => {
  const total = within(2000, () => range(51).reduce((sum, k) => (sum + numOfArrays(50, 100, k)) % 1000000007, 0));
  equal(total, Number(100n ** 50n % 1000000007n));
});
