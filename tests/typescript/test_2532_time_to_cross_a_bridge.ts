import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { findCrossingTime } from "./solution.js";

function brute(n: number, k: number, time: number[][]): number {
  const cost = (i: number): number => time[i][0] + time[i][2];
  const order = range(k).sort((a, b) => cost(b) - cost(a) || b - a);
  const side = Array<string>(k).fill("left");
  const readyAt = Array<number>(k).fill(0);
  let bridgeFreeAt = 0;
  let sent = 0;
  let returned = 0;
  for (let now = 0; ; now++) {
    if (bridgeFreeAt > now) continue;
    if (returned === n) return now;
    let worker = order.find((i) => side[i] === "right" && readyAt[i] <= now);
    if (worker !== undefined) {
      bridgeFreeAt = now + time[worker][2];
      readyAt[worker] = bridgeFreeAt + time[worker][3];
      side[worker] = "left";
      returned++;
      continue;
    }
    worker = order.find((i) => side[i] === "left" && readyAt[i] <= now);
    if (worker !== undefined && sent < n) {
      bridgeFreeAt = now + time[worker][0];
      readyAt[worker] = bridgeFreeAt + time[worker][1];
      side[worker] = "right";
      sent++;
    }
  }
}

test("examples", () => {
  equal(findCrossingTime(1, 3, [[1, 1, 2, 1], [1, 1, 3, 1], [1, 1, 4, 1]]), 6);
  equal(findCrossingTime(3, 2, [[1, 5, 1, 8], [10, 10, 10, 10]]), 37);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const n = r.int(1, 8);
    const k = r.int(1, 5);
    const limit = r.pick([2, 6, 20]);
    const time = range(k).map(() => r.ints(4, 1, limit));
    equal(findCrossingTime(n, k, time), brute(n, k, time), [n, k, time]);
  }
});

test("large", () => {
  const n = 10000;
  equal(within(2000, () => findCrossingTime(n, 1, [[1000, 1000, 1000, 1000]])), 4e7 - 1000);
  // Groups of 1001 go right before the first box is ready; only the last, smaller group waits for 10 minutes.
  equal(within(2000, () => findCrossingTime(n, n, Array(n).fill([1, 1000, 1, 1000]))), 2 * n + 10);
  equal(within(2000, () => findCrossingTime(n, n, Array(n).fill([1000, 1, 1000, 1]))), 2000 * n);
});
