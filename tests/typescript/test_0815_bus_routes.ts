import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { numBusesToDestination } from "./solution.js";

function brute(routes: number[][], source: number, target: number): number {
  let reached = new Set([source]);
  for (let buses = 0; ; buses++) {
    if (reached.has(target)) return buses;
    const next = new Set([...reached, ...routes.filter((stops) => stops.some((stop) => reached.has(stop))).flat()]);
    if (next.size === reached.size) return -1;
    reached = next;
  }
}

test("examples", () => {
  equal(numBusesToDestination([[1, 2, 7], [3, 6, 7]], 1, 6), 2);
  equal(numBusesToDestination([[7, 12], [4, 5, 15], [6], [15, 19], [9, 12, 13]], 15, 12), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const stops = r.int(2, 12);
    const routes = range(r.int(1, 6)).map(() => r.shuffle(range(stops)).slice(0, r.int(1, Math.min(4, stops))));
    const [source, target] = [r.int(0, stops), r.int(0, stops)];
    equal(numBusesToDestination(routes, source, target), brute(routes, source, target), [routes, source, target]);
  }
});

test("large", () => {
  const chain = range(500).map((i) => range(200, i * 199));
  equal(within(2000, () => numBusesToDestination(chain, 0, 499 * 199 + 199)), 500);
  const shared = range(500).map((i) => [...range(199), 1000 + i]);
  equal(within(2000, () => numBusesToDestination(shared, 1000, 1499)), 2);
});
