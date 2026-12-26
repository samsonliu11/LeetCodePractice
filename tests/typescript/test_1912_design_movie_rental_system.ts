import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { MovieRentingSystem } from "./solution.js";

test("examples", () => {
  const target = new MovieRentingSystem(3, [[0, 1, 5], [0, 2, 6], [0, 3, 7], [1, 1, 4], [1, 2, 7], [2, 1, 5]]);
  equal(target.search(1), [1, 0, 2]);
  target.rent(0, 1);
  target.rent(1, 2);
  equal(target.report(), [[0, 1], [1, 2]]);
  target.drop(1, 2);
  equal(target.search(2), [0, 1]);
});

test("random operation sequences", () => {
  const r = new Random();
  for (let round = 0; round < 300; round++) {
    const n = r.int(1, 8);
    const entries = range(n).flatMap((shop) =>
      [1, 2, 10000].filter(() => r.bool(0.7)).map((movie) => [shop, movie, r.pick([1, 2, 3, 10000])]));
    if (entries.length === 0) continue;
    const system = new MovieRentingSystem(n, entries);
    const rented = new Set<number[]>();
    const top = (items: number[][]): number[][] =>
      items.sort((a, b) => a[2] - b[2] || a[0] - b[0] || a[1] - b[1]).slice(0, 5);
    for (let i = 0; i < 60; i++) {
      const entry = r.pick(entries);
      const action = r.int(0, 3);
      if (action === 0) {
        const movie = r.pick([1, 2, 10000, 77]);
        const expected = top(entries.filter((other) => other[1] === movie && !rented.has(other)));
        equal(system.search(movie), expected.map(([shop]) => shop));
      } else if (action === 1) {
        equal(system.report(), top([...rented]).map(([shop, movie]) => [shop, movie]));
      } else if (rented.has(entry)) {
        system.drop(entry[0], entry[1]);
        rented.delete(entry);
      } else {
        system.rent(entry[0], entry[1]);
        rented.add(entry);
      }
    }
  }
});

test("large", () => {
  const entries = range(100000).map((i) => [299999 - i, 10000, 10000 - (i % 7)]);
  within(2000, () => {
    const system = new MovieRentingSystem(300000, entries);
    const cheapest = system.search(10000);
    for (let i = 0; i < 25000; i++) {
      system.rent(cheapest[0], 10000);
      if (i % 2) system.report();
      else system.search(10000);
      system.drop(cheapest[0], 10000);
    }
    equal(system.search(10000), cheapest);
    equal(system.report(), []);
  });
});
