import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { minRefuelStops } from "./solution.js";

test("examples", () => {
  equal(minRefuelStops(1, 1, []), 0);
  equal(minRefuelStops(100, 1, [[10, 100]]), -1);
  equal(minRefuelStops(100, 10, [[10, 60], [20, 30], [30, 30], [60, 40]]), 2);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const target = r.int(2, 30);
    const positions = sorted(r.shuffle(range(target - 1, 1)).slice(0, r.int(0, 8)));
    const stations = positions.map((position) => [position, r.int(1, 10)]);
    const startFuel = r.int(1, 12);
    let best = Infinity;
    for (let mask = 0; mask < 1 << stations.length; mask++) {
      const chosen = stations.filter((_, i) => (mask >> i) & 1);
      let reach = startFuel;
      for (const [position, fuel] of chosen) if (position <= reach) reach += fuel;
        else reach = -Infinity;
      if (reach >= target) best = Math.min(best, chosen.length);
    }
    equal(minRefuelStops(target, startFuel, stations), best === Infinity ? -1 : best, [target, startFuel, stations]);
  }
});

test("large", () => {
  const stations = range(500, 1).map((position) => [position, position]);
  equal(within(2000, () => minRefuelStops(1e9, 1, stations)), -1);
  equal(within(2000, () => minRefuelStops(501, 1, stations.map(([position]) => [position, 1]))), 500);
  equal(minRefuelStops(1e9, 999999999, [[1, 999999998], [2, 999999999]]), 1);
});
