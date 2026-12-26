import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { MyCalendarThree } from "./solution.js";

test("examples", () => {
  const target = new MyCalendarThree();
  equal(target.book(10, 20), 1);
  equal(target.book(50, 60), 1);
  equal(target.book(10, 40), 2);
  equal(target.book(5, 15), 3);
  equal(target.book(5, 10), 3);
  equal(target.book(25, 55), 3);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 300; round++) {
    const calendar = new MyCalendarThree();
    const load = Array<number>(20).fill(0);
    const scale = r.pick([1, 5e7]);
    for (let i = 0; i < 25; i++) {
      const [start, end] = sorted(r.shuffle(range(20)).slice(0, 2));
      for (let t = start; t < end; t++) load[t]++;
      equal(calendar.book(start * scale, end * scale), Math.max(...load));
    }
  }
});

test("large", () => {
  within(2000, () => {
    const calendar = new MyCalendarThree();
    for (let i = 0; i < 400; i++) equal(calendar.book(i, 1e9 - i), i + 1);
  });
});
