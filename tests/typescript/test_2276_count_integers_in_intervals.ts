import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { CountIntervals } from "./solution.js";

test("examples", () => {
  const target = new CountIntervals();
  target.add(2, 3);
  target.add(7, 10);
  equal(target.count(), 6);
  target.add(5, 8);
  equal(target.count(), 8);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const intervals = new CountIntervals();
    const present = new Set<number>();
    for (let i = 0; i < 20; i++) {
      const left = r.int(1, 60);
      const right = left + r.int(0, 8);
      intervals.add(left, right);
      for (let x = left; x <= right; x++) present.add(x);
      equal(intervals.count(), present.size);
    }
  }
});

test("large", () => {
  within(2000, () => {
    const intervals = new CountIntervals();
    for (let i = 0; i < 99997; i++) intervals.add(((i * 7919) % 99997) * 10000 + 1, ((i * 7919) % 99997) * 10000 + 1);
    equal(intervals.count(), 99997);
    intervals.add(1, 1e9);
    equal(intervals.count(), 1e9);
  });
});
