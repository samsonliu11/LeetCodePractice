import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { SORTracker } from "./solution.js";

test("examples", () => {
  const target = new SORTracker();
  target.add("bradford", 2);
  target.add("branford", 3);
  equal(target.get(), "branford");
  target.add("alps", 2);
  equal(target.get(), "alps");
  target.add("orland", 2);
  equal(target.get(), "bradford");
  target.add("orlando", 3);
  equal(target.get(), "bradford");
  target.add("alpine", 2);
  equal(target.get(), "bradford");
  equal(target.get(), "orland");
});

test("random operation sequences", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const tracker = new SORTracker();
    const places = new Map<string, number>();
    let queries = 0;
    for (let i = 0; i < 60; i++) {
      if (queries < places.size && r.bool()) {
        const ranked = [...places].sort((a, b) => b[1] - a[1] || (a[0] < b[0] ? -1 : 1));
        equal(tracker.get(), ranked[queries++][0]);
        continue;
      }
      const name = r.string("ab", r.int(1, 10));
      if (places.has(name)) continue;
      const score = r.pick([1, 2, 3, 100000]);
      places.set(name, score);
      tracker.add(name, score);
    }
  }
});

test("large", () => {
  const letters = (i: number): string => i.toString().replace(/\d/g, (d) => String.fromCharCode(97 + Number(d)));
  within(2000, () => {
    const tracker = new SORTracker();
    for (let i = 1; i <= 20000; i++) tracker.add(letters(i), i);
    for (let i = 20000; i > 0; i--) equal(tracker.get(), letters(i));
  });
});
