import test from "node:test";

import { equal, permutations, range, sorted } from "./helpers.js";
import { getPermutation } from "./solution.js";

test("examples", () => {
  equal(getPermutation(3, 3), "213");
  equal(getPermutation(4, 9), "2314");
  equal(getPermutation(3, 1), "123");
});

test("all ranks up to n = 6", () => {
  for (let n = 1; n <= 6; n++) {
    const ordered = sorted([...permutations(range(n, 1))].map((order) => Number(order.join(""))));
    ordered.forEach((expected, i) => equal(getPermutation(n, i + 1), String(expected), [n, i + 1]));
  }
});

test("large", () => {
  equal(getPermutation(9, 362880), "987654321");
  equal(getPermutation(9, 1), "123456789");
  equal(getPermutation(9, 40321), "213456789");
});
