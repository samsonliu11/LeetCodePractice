import test from "node:test";

import { Random, equal, sorted, within } from "./helpers.js";
import { MKAverage } from "./solution.js";

test("examples", () => {
  const target = new MKAverage(3, 1);
  target.addElement(3);
  target.addElement(1);
  equal(target.calculateMKAverage(), -1);
  target.addElement(10);
  equal(target.calculateMKAverage(), 3);
  target.addElement(5);
  target.addElement(5);
  target.addElement(5);
  equal(target.calculateMKAverage(), 5);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 60; round++) {
    const k = r.int(1, 4);
    const m = r.int(2 * k + 1, 2 * k + 5);
    const average = new MKAverage(m, k);
    const stream: number[] = [];
    for (let i = 0; i < 40; i++) {
      stream.push(r.pick([1, 2, 3, 100000, r.int(1, 100000)]));
      average.addElement(stream[i]);
      const middle = sorted(stream.slice(-m)).slice(k, -k);
      const expected = i + 1 < m ? -1 : Math.floor(middle.reduce((a, b) => a + b, 0) / middle.length);
      equal(average.calculateMKAverage(), expected, [m, k, stream]);
    }
  }
});

test("large", () => {
  within(2000, () => {
    const average = new MKAverage(50000, 24999);
    for (let i = 0; i < 50000; i++) average.addElement(100000 - i);
    // The two middle elements are 75000 and 75001.
    for (let i = 0; i < 50000; i++) equal(average.calculateMKAverage(), 75000);
  });
});
