import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { Skiplist } from "./solution.js";

test("examples", () => {
  const target = new Skiplist();
  target.add(1);
  target.add(2);
  target.add(3);
  equal(target.search(0), false);
  target.add(4);
  equal(target.search(1), true);
  equal(target.erase(0), false);
  equal(target.erase(1), true);
  equal(target.search(1), false);
});

test("random operation sequences", () => {
  const r = new Random();
  for (let round = 0; round < 300; round++) {
    const list = new Skiplist();
    const items: number[] = [];
    for (let i = 0; i < 100; i++) {
      const value = r.pick([0, 1, 2, 3, 4, 5, 20000]);
      const action = r.int(0, 2);
      const at = items.indexOf(value);
      if (action === 0) {
        list.add(value);
        items.push(value);
      } else if (action === 1) {
        equal(list.search(value), at >= 0);
      } else {
        equal(list.erase(value), at >= 0);
        if (at >= 0) items.splice(at, 1);
      }
    }
  }
});

test("large", () => {
  within(2000, () => {
    const list = new Skiplist();
    let mismatches = 0;
    for (let value = 0; value < 16000; value++) list.add(value);
    for (let value = 0; value < 16000; value++) if (!list.search(value)) mismatches++;
    for (let value = 15999; value >= 0; value--) if (!list.erase(value) || list.search(value)) mismatches++;
    equal(mismatches, 0);
  });
});
