import test from "node:test";

import { Random, equal, sorted, within } from "./helpers.js";
import { SummaryRanges } from "./solution.js";

test("examples", () => {
  const target = new SummaryRanges();
  target.addNum(1);
  equal(target.getIntervals(), [[1, 1]]);
  target.addNum(3);
  equal(target.getIntervals(), [[1, 1], [3, 3]]);
  target.addNum(7);
  equal(target.getIntervals(), [[1, 1], [3, 3], [7, 7]]);
  target.addNum(2);
  equal(target.getIntervals(), [[1, 3], [7, 7]]);
  target.addNum(6);
  equal(target.getIntervals(), [[1, 3], [6, 7]]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const summary = new SummaryRanges();
    const seen = new Set<number>();
    for (let i = 0; i < 25; i++) {
      const value = r.int(0, 24);
      seen.add(value);
      summary.addNum(value);
      const expected: number[][] = [];
      for (const v of sorted(seen)) {
        if (seen.has(v - 1)) expected[expected.length - 1][1] = v;
        else expected.push([v, v]);
      }
      equal(summary.getIntervals(), expected);
    }
  }
});

test("large", () => {
  within(2000, () => {
    const summary = new SummaryRanges();
    for (let value = 0; value <= 10000; value += 2) summary.addNum(value);
    for (let i = 0; i < 100; i++) equal(summary.getIntervals().length, 5001);
    for (let value = 9999; value > 0; value -= 2) summary.addNum(value);
    equal(summary.getIntervals(), [[0, 10000]]);
  });
});
