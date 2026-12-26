import test from "node:test";

import { equal, range, within } from "./helpers.js";
import { waysToFillArray } from "./solution.js";

test("examples", () => {
  equal(waysToFillArray([[2, 6], [5, 1], [73, 660]]), [4, 1, 50734910]);
  equal(waysToFillArray([[1, 1], [2, 2], [3, 3], [4, 4], [5, 5]]), [1, 2, 3, 10, 5]);
});

test("small arrays", () => {
  const queries: number[][] = [];
  const expected: number[] = [];
  let ways = Array<number>(61).fill(0);
  ways[1] = 1;
  for (let n = 1; n <= 12; n++) {
    ways = ways.map((_, k) => range(k, 1).reduce((sum, last) => sum + (k % last ? 0 : ways[k / last]), 0));
    for (let k = 1; k <= 60; k++) {
      queries.push([n, k]);
      expected.push(ways[k]);
    }
  }
  equal(waysToFillArray(queries), expected);
});

test("large", () => {
  const choose = (n: bigint, k: bigint): bigint => (k === 0n ? 1n : (choose(n, k - 1n) * (n - k + 1n)) / k);
  const queries = Array<number[]>(10000).fill([10000, 8192]);
  equal(within(2000, () => waysToFillArray(queries)), Array(10000).fill(Number(choose(10012n, 13n) % 1000000007n)));
  equal(within(2000, () => waysToFillArray(Array(10000).fill([10000, 9973]))), Array(10000).fill(10000));
});
