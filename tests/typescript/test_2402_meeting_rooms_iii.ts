import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { mostBooked } from "./solution.js";

function brute(n: number, meetings: number[][]): number {
  const waiting = [...meetings].sort((a, b) => a[0] - b[0]);
  const busyUntil = Array<number>(n).fill(0);
  const held = Array<number>(n).fill(0);
  for (let time = 0; waiting.length > 0; time++) {
    for (let room = 0; room < n; room++) {
      if (busyUntil[room] > time || waiting.length === 0 || waiting[0][0] > time) continue;
      busyUntil[room] = time + waiting[0][1] - waiting[0][0];
      held[room]++;
      waiting.splice(0, 1);
    }
  }
  return held.indexOf(Math.max(...held));
}

test("examples", () => {
  equal(mostBooked(2, [[0, 10], [1, 5], [2, 7], [3, 4]]), 0);
  equal(mostBooked(3, [[1, 20], [2, 10], [3, 5], [4, 9], [6, 8]]), 1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const starts = r.shuffle(range(15)).slice(0, r.int(1, 12));
    const meetings = starts.map((start) => [start, start + r.int(1, 10)]);
    const n = r.int(1, 5);
    equal(mostBooked(n, meetings), brute(n, meetings), [n, meetings]);
  }
});

test("large", () => {
  const meetings = range(100000).map((i) => [i, 500000]);
  equal(within(2000, () => mostBooked(100, meetings)), 0);
  equal(within(2000, () => mostBooked(1, meetings)), 0);
});
