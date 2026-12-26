import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { boxDelivering } from "./solution.js";

function brute(boxes: number[][], maxBoxes: number, maxWeight: number): number {
  const best = [0];
  for (let end = 1; end <= boxes.length; end++) {
    best.push(Infinity);
    for (let start = 0; start < end; start++) {
      const load = boxes.slice(start, end);
      if (load.length > maxBoxes || load.reduce((sum, box) => sum + box[1], 0) > maxWeight) continue;
      const trips = 2 + load.filter((box, i) => i > 0 && box[0] !== load[i - 1][0]).length;
      best[end] = Math.min(best[end], best[start] + trips);
    }
  }
  return best[boxes.length];
}

test("examples", () => {
  equal(boxDelivering([[1, 1], [2, 1], [1, 1]], 2, 3, 3), 4);
  equal(boxDelivering([[1, 2], [3, 3], [3, 1], [3, 1], [2, 4]], 3, 3, 6), 6);
  equal(boxDelivering([[1, 4], [1, 2], [2, 1], [2, 1], [3, 2], [3, 4]], 3, 6, 7), 6);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 5000; round++) {
    const ports = r.int(1, 4);
    const maxWeight = r.int(1, 12);
    const maxBoxes = r.int(1, 6);
    const boxes = range(r.int(1, 14)).map(() => [r.int(1, ports), r.int(1, maxWeight)]);
    equal(boxDelivering(boxes, ports, maxBoxes, maxWeight), brute(boxes, maxBoxes, maxWeight), [boxes, maxBoxes, maxWeight]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => boxDelivering(range(n).map((i) => [1 + (i % 2), 1]), 2, n, n)), n + 1);
  equal(within(2000, () => boxDelivering(Array(n).fill([1, 1]), 1, n, n)), 2);
  equal(within(2000, () => boxDelivering(Array(n).fill([1, n]), 1, n, n)), 2 * n);
});
