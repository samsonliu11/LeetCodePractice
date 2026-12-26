import test from "node:test";

import { equal, range, within } from "./helpers.js";
import { idealArrays } from "./solution.js";

test("examples", () => {
  equal(idealArrays(2, 5), 10);
  equal(idealArrays(5, 3), 11);
});

test("small inputs", () => {
  for (let maxValue = 1; maxValue <= 40; maxValue++) {
    let ending = Array<number>(maxValue + 1).fill(1);
    ending[0] = 0;
    for (let n = 2; n <= 9; n++) {
      ending = ending.map((_, v) => range(v, 1).reduce((sum, d) => sum + (v % d ? 0 : ending[d]), 0));
      equal(idealArrays(n, maxValue), ending.reduce((a, b) => a + b, 0), [n, maxValue]);
    }
  }
});

test("large", () => {
  // Independent count by chains of distinct values: C(n - 1, length - 1) arrays for each chain.
  const [n, limit] = [10000, 10000];
  let chains = Array<bigint>(limit + 1).fill(1n);
  chains[0] = 0n;
  let [expected, choose] = [0n, 1n];
  for (let length = 1; length <= 14; length++) {
    expected += choose * chains.reduce((a, b) => a + b, 0n);
    choose = (choose * BigInt(n - length)) / BigInt(length);
    const next = Array<bigint>(limit + 1).fill(0n);
    for (let v = 1; v <= limit; v++) for (let w = 2 * v; w <= limit; w += v) next[w] += chains[v];
    chains = next;
  }
  equal(within(2000, () => idealArrays(n, limit)), Number(expected % 1000000007n));
  equal(idealArrays(10000, 1), 1);
});
