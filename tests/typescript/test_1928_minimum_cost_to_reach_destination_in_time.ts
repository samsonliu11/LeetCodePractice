import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minCost } from "./solution.js";

function brute(maxTime: number, edges: number[][], fees: number[]): number {
  let best = Infinity;
  // Fees are positive, so an optimal journey never revisits a city.
  const walk = (city: number, time: number, cost: number, seen: number[]): void => {
    if (city === fees.length - 1) best = Math.min(best, cost);
    for (const [x, y, minutes] of edges) {
      if (x !== city && y !== city) continue;
      const next = x + y - city;
      if (time + minutes <= maxTime && !seen.includes(next)) walk(next, time + minutes, cost + fees[next], [...seen, next]);
    }
  };
  walk(0, 0, fees[0], [0]);
  return best === Infinity ? -1 : best;
}

test("examples", () => {
  equal(minCost(30, [[0, 1, 10], [1, 2, 10], [2, 5, 10], [0, 3, 1], [3, 4, 10], [4, 5, 15]], [5, 1, 2, 20, 20, 3]), 11);
  equal(minCost(29, [[0, 1, 10], [1, 2, 10], [2, 5, 10], [0, 3, 1], [3, 4, 10], [4, 5, 15]], [5, 1, 2, 20, 20, 3]), 48);
  equal(minCost(25, [[0, 1, 10], [1, 2, 10], [2, 5, 10], [0, 3, 1], [3, 4, 10], [4, 5, 15]], [5, 1, 2, 20, 20, 3]), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(2, 6);
    const edges: number[][] = [...r.tree(n), ...r.tree(n).slice(0, r.int(0, 4))].map((edge) => [...edge, r.int(1, 9)]);
    const fees = r.ints(n, 1, 20);
    const maxTime = r.int(1, 25);
    equal(minCost(maxTime, edges, fees), brute(maxTime, edges, fees), [maxTime, edges, fees]);
  }
});

test("large", () => {
  const path = range(999).map((v) => [v, v + 1, 1]);
  const fees = Array<number>(1000).fill(1000);
  equal(within(2000, () => minCost(1000, path, fees)), 1000000);
  equal(within(2000, () => minCost(998, path, fees)), -1);
});
