import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { busiestServers } from "./solution.js";

function brute(k: number, arrival: number[], load: number[]): number[] {
  const freeAt = Array<number>(k).fill(0);
  const handled = Array<number>(k).fill(0);
  arrival.forEach((time, i) => {
    const server = range(k).map((step) => (i + step) % k).find((candidate) => freeAt[candidate] <= time);
    if (server === undefined) return;
    freeAt[server] = time + load[i];
    handled[server]++;
  });
  return range(k).filter((server) => handled[server] === Math.max(...handled));
}

test("examples", () => {
  equal(sorted(busiestServers(3, [1, 2, 3, 4, 5], [5, 2, 3, 3, 3])), sorted([1]));
  equal(sorted(busiestServers(3, [1, 2, 3, 4], [1, 2, 1, 2])), sorted([0]));
  equal(sorted(busiestServers(3, [1, 2, 3], [10, 12, 11])), sorted([0, 1, 2]));
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const k = r.int(1, 7);
    const n = r.int(1, 25);
    let time = 0;
    const arrival = range(n).map(() => (time += r.int(1, 3)));
    const load = r.ints(n, 1, r.pick([2, 8, 20]));
    equal(sorted(busiestServers(k, arrival, load)), brute(k, arrival, load), [k, arrival, load]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => busiestServers(n, range(n, 1), Array(n).fill(1e9))).length, n);
  // Server 0 is held for good, so the second round shifts by one and server 1 also gets the last request.
  const half = n / 2;
  const load = Array<number>(n).fill(half - 1);
  load[0] = 1e9;
  equal(within(2000, () => busiestServers(half, range(n, 1), load)), [1]);
});
