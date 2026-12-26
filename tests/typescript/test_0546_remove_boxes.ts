import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { removeBoxes } from "./solution.js";

const memo = new Map<string, number>([["", 0]]);

function brute(boxes: number[]): number {
  const key = boxes.join();
  const known = memo.get(key);
  if (known !== undefined) return known;
  let best = 0;
  for (let i = 0; i < boxes.length; i++) {
    for (let j = i; j < boxes.length && boxes[j] === boxes[i]; j++) {
      best = Math.max(best, (j - i + 1) ** 2 + brute(boxes.toSpliced(i, j - i + 1)));
    }
  }
  memo.set(key, best);
  return best;
}

test("examples", () => {
  equal(removeBoxes([1, 3, 2, 2, 2, 3, 4, 3, 1]), 23);
  equal(removeBoxes([1, 1, 1]), 9);
  equal(removeBoxes([1]), 1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const boxes = r.ints(r.int(1, 10), 1, r.int(1, 4));
    equal(removeBoxes(boxes), brute(boxes), boxes);
  }
});

test("large", () => {
  equal(within(2000, () => removeBoxes(Array(100).fill(7))), 10000);
  // Remove one color box by box, then the other at once.
  equal(within(2000, () => removeBoxes(range(100).map((i) => 1 + (i % 2)))), 2550);
  equal(within(2000, () => removeBoxes(range(100, 1))), 100);
});
