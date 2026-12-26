import test from "node:test";

import { Random, close, equal, range, sorted, within } from "./helpers.js";
import { getCollisionTimes } from "./solution.js";

function brute(cars: number[][]): number[] {
  // Exact event simulation of the fleets with fractions of small integers.
  const n = cars.length;
  const times = Array<number>(n).fill(-1);
  let fleets = cars.map(([position, speed], i) => ({ position, speed, first: i }));
  for (let now = 0; ; ) {
    let soonest = Infinity;
    for (let f = 0; f + 1 < fleets.length; f++) {
      const [a, b] = [fleets[f], fleets[f + 1]];
      if (a.speed > b.speed) soonest = Math.min(soonest, (b.position - a.position) / (a.speed - b.speed));
    }
    if (soonest === Infinity) return times;
    now += soonest;
    const moved = fleets.map((fleet) => ({ ...fleet, position: fleet.position + soonest * fleet.speed }));
    fleets = [];
    moved.forEach((fleet, f) => {
      const last = fleets[fleets.length - 1];
      if (last && fleet.position - last.position < 1e-9) {
        times[fleet.first - 1] = now;
        last.speed = Math.min(last.speed, fleet.speed);
      } else {
        fleets.push(moved[f]);
      }
    });
  }
}

test("examples", () => {
  close(getCollisionTimes([[1, 2], [2, 1], [4, 3], [7, 2]]), [1.0, -1.0, 3.0, -1.0]);
  close(getCollisionTimes([[3, 4], [5, 4], [6, 3], [9, 1]]), [2.0, 1.0, 1.5, -1.0]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const positions = sorted(r.shuffle(range(25, 1)).slice(0, r.int(1, 8)));
    const cars = positions.map((position) => [position, r.int(1, 7)]);
    close(getCollisionTimes(cars), brute(cars), 1e-6, cars);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => getCollisionTimes(range(n, 1).map((x) => [x, n + 1 - x]))), [...Array(n - 1).fill(1), -1]);
  const wall = within(2000, () => getCollisionTimes(range(n, 1).map((x) => [x, x < n ? 1000000 - (n - x) : 1])));
  close(wall[0], (n - 1) / (900001 - 1));
});
