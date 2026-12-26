import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { minimumFinishTime } from "./solution.js";

test("examples", () => {
  equal(minimumFinishTime([[2, 3], [3, 4]], 5, 4), 21);
  equal(minimumFinishTime([[1, 10], [2, 2], [3, 4]], 6, 5), 25);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const tires = range(r.int(1, 4)).map(() => [r.int(1, 6), r.int(2, 4)]);
    const changeTime = r.int(1, 30);
    const numLaps = r.int(1, 9);
    // Best time after each lap by tire and age.
    let states = tires.map(([first, factor]) => ({ time: first, first, factor, next: first * factor }));
    for (let lap = 2; lap <= numLaps; lap++) {
      const fastest = Math.min(...states.map((state) => state.time));
      states = [
        ...states.map((state) => ({ ...state, time: state.time + state.next, next: state.next * state.factor })),
        ...tires.map(([first, factor]) => ({ time: fastest + changeTime + first, first, factor, next: first * factor })),
      ];
    }
    equal(minimumFinishTime(tires, changeTime, numLaps), Math.min(...states.map((state) => state.time)), [tires, changeTime, numLaps]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => minimumFinishTime(Array(n).fill([100000, 100000]), 100000, 1000)), 2e8 - 1e5);
  // Runs of 17 laps cost 2^17 - 1 and one change; runs of 16 laps 2^16 - 1 and one change.
  ok(within(2000, () => minimumFinishTime(Array(n).fill([1, 2]), 100000, 1000)) < 63 * (65535 + 100000));
});
