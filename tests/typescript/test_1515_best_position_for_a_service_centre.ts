import test from "node:test";

import { Random, close, range, within } from "./helpers.js";
import { getMinDistSum } from "./solution.js";

// Weiszfeld's iteration, restricted to the best result seen including the positions themselves.
function reference(positions: number[][]): number {
  const total = (x: number, y: number): number => positions.reduce((sum, [a, b]) => sum + Math.hypot(a - x, b - y), 0);
  let best = Math.min(...positions.map(([x, y]) => total(x, y)));
  let [x, y] = [49.123, 51.456];
  for (let round = 0; round < 20000; round++) {
    let [sumX, sumY, weight] = [0, 0, 0];
    for (const [a, b] of positions) {
      const w = 1 / Math.max(1e-12, Math.hypot(a - x, b - y));
      [sumX, sumY, weight] = [sumX + a * w, sumY + b * w, weight + w];
    }
    [x, y] = [sumX / weight, sumY / weight];
  }
  best = Math.min(best, total(x, y));
  return best;
}

test("examples", () => {
  close(getMinDistSum([[0, 1], [1, 0], [1, 2], [2, 1]]), 4.0);
  close(getMinDistSum([[1, 1], [3, 3]]), 2.82843);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 25; round++) {
    const limit = r.pick([3, 100]);
    const positions = range(r.int(1, 7)).map(() => r.ints(2, 0, limit));
    close(getMinDistSum(positions), reference(positions), 1e-5, positions);
  }
});

test("large", () => {
  const corners = range(48).map((i) => [i % 2 ? 100 : 0, i % 4 < 2 ? 100 : 0]);
  close(within(2000, () => getMinDistSum(corners)), 48 * Math.hypot(50, 50), 1e-5);
  close(getMinDistSum([[100, 100]]), 0, 1e-5);
  close(getMinDistSum([[0, 0], [0, 0], [100, 37]]), Math.hypot(100, 37), 1e-5);
});
