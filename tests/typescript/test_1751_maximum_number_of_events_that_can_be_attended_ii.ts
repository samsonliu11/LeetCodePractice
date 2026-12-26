import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { maxValue } from "./solution.js";

test("examples", () => {
  equal(maxValue([[1, 2, 4], [3, 4, 3], [2, 3, 1]], 2), 7);
  equal(maxValue([[1, 2, 4], [3, 4, 3], [2, 3, 10]], 2), 10);
  equal(maxValue([[1, 1, 1], [2, 2, 2], [3, 3, 3], [4, 4, 4]], 3), 9);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const events = range(r.int(1, 8)).map(() => {
      const start = r.int(1, 12);
      return [start, start + r.int(0, 4), r.int(1, 10)];
    });
    const k = r.int(1, events.length);
    let best = 0;
    for (let mask = 0; mask < 1 << events.length; mask++) {
      const chosen = events.filter((_, i) => (mask >> i) & 1).sort((a, b) => a[0] - b[0]);
      if (chosen.length > k || chosen.some((event, i) => i > 0 && event[0] <= chosen[i - 1][1])) continue;
      best = Math.max(best, chosen.reduce((sum, event) => sum + event[2], 0));
    }
    equal(maxValue(events, k), best, [events, k]);
  }
});

test("large", () => {
  const events = (n: number): number[][] => range(n, 1).map((day) => [day, day, 1000000]);
  const [few, many] = [events(1000), events(1000000)];
  equal(within(2000, () => maxValue(few, 1000)), 1e9);
  equal(within(2000, () => maxValue(many, 1)), 1e6);
});
