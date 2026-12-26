import test from "node:test";

import { Random, close, sorted, within } from "./helpers.js";
import { MedianFinder } from "./solution.js";

test("examples", () => {
  const target = new MedianFinder();
  target.addNum(1);
  target.addNum(2);
  close(target.findMedian(), 1.5);
  target.addNum(3);
  close(target.findMedian(), 2.0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 300; round++) {
    const finder = new MedianFinder();
    const values: number[] = [];
    const limit = r.pick([2, 10, 100000]);
    for (let i = 0; i < 30; i++) {
      values.push(r.int(-limit, limit));
      finder.addNum(values[i]);
      const ordered = sorted(values);
      close(finder.findMedian(), (ordered[i >> 1] + ordered[(i + 1) >> 1]) / 2, 1e-9, values);
    }
  }
});

test("large", () => {
  within(2000, () => {
    for (const sign of [1, -1]) {
      const finder = new MedianFinder();
      for (let i = 1; i <= 50000; i++) finder.addNum(sign * i);
      close(finder.findMedian(), sign * 25000.5);
    }
  });
});
