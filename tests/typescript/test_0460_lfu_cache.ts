import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { LFUCache } from "./solution.js";

test("examples", () => {
  const target = new LFUCache(2);
  target.put(1, 1);
  target.put(2, 2);
  equal(target.get(1), 1);
  target.put(3, 3);
  equal(target.get(2), -1);
  equal(target.get(3), 3);
  target.put(4, 4);
  equal(target.get(1), -1);
  equal(target.get(3), 3);
  equal(target.get(4), 4);
});

test("random operation sequences", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const capacity = r.int(1, 5);
    const cache = new LFUCache(capacity);
    let entries: { key: number; value: number; uses: number; time: number }[] = [];
    for (let time = 0; time < 80; time++) {
      const key = r.int(0, 7);
      const entry = entries.find((other) => other.key === key);
      if (r.bool()) {
        equal(cache.get(key), entry ? entry.value : -1);
      } else {
        const value = r.int(0, 1e9);
        cache.put(key, value);
        if (entry) {
          entry.value = value;
        } else {
          if (entries.length === capacity) {
            const victim = [...entries].sort((a, b) => a.uses - b.uses || a.time - b.time)[0];
            entries = entries.filter((other) => other !== victim);
          }
          entries.push({ key, value, uses: 1, time });
        }
      }
      if (entry) [entry.uses, entry.time] = [entry.uses + 1, time];
    }
  }
});

test("large", () => {
  within(2000, () => {
    const cache = new LFUCache(10000);
    let mismatches = 0;
    for (let i = 0; i < 100000; i++) cache.put(i, i);
    for (let i = 0; i < 100000; i++) if (cache.get(i) !== (i >= 90000 ? i : -1)) mismatches++;
    equal(mismatches, 0);
  });
});
