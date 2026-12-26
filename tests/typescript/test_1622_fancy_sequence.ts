import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { Fancy } from "./solution.js";

test("examples", () => {
  const target = new Fancy();
  target.append(2);
  target.addAll(3);
  target.append(7);
  target.multAll(2);
  equal(target.getIndex(0), 10);
  target.addAll(3);
  target.append(10);
  target.multAll(2);
  equal(target.getIndex(0), 26);
  equal(target.getIndex(1), 34);
  equal(target.getIndex(2), 20);
});

test("random operation sequences", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const fancy = new Fancy();
    let values: bigint[] = [];
    for (let i = 0; i < 60; i++) {
      const amount = r.pick([1, 2, 97, 100, r.int(1, 100)]);
      const action = r.int(0, 3);
      if (action === 0) {
        fancy.append(amount);
        values.push(BigInt(amount));
      } else if (action === 1) {
        fancy.addAll(amount);
        values = values.map((value) => value + BigInt(amount));
      } else if (action === 2) {
        fancy.multAll(amount);
        values = values.map((value) => value * BigInt(amount));
      }
      const index = r.int(0, values.length);
      equal(fancy.getIndex(index), index < values.length ? Number(values[index] % 1000000007n) : -1);
    }
  }
});

test("large", () => {
  let expected = 1n;
  const fancy = new Fancy();
  within(2000, () => {
    fancy.append(1);
    for (let i = 0; i < 49999; i++) {
      fancy.multAll(100);
      fancy.addAll(99);
    }
  });
  for (let i = 0; i < 49999; i++) expected = (expected * 100n + 99n) % 1000000007n;
  equal(fancy.getIndex(0), Number(expected));
  equal(fancy.getIndex(100000), -1);
});
