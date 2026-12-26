import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minimumTotalDistance } from "./solution.js";

function brute(robot: number[], capacity: number[], factory: number[][]): number {
  if (robot.length === 0) return 0;
  let best = Infinity;
  factory.forEach(([position], j) => {
    if (capacity[j] === 0) return;
    const rest = brute(robot.slice(1), capacity.with(j, capacity[j] - 1), factory);
    best = Math.min(best, rest + Math.abs(robot[0] - position));
  });
  return best;
}

test("examples", () => {
  equal(minimumTotalDistance([0, 4, 6], [[2, 2], [6, 2]]), 4);
  equal(minimumTotalDistance([1, -1], [[-2, 1], [2, 1]]), 2);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const robot = r.shuffle(range(20, -10)).slice(0, r.int(1, 5));
    const factory = r.shuffle(range(20, -10)).slice(0, r.int(1, 4)).map((position) => [position, r.int(0, robot.length)]);
    const limits = factory.map(([, limit]) => limit);
    if (limits.reduce((a, b) => a + b, 0) < robot.length) continue;
    equal(minimumTotalDistance(robot, factory), brute(robot, limits, factory), [robot, factory]);
  }
});

test("large", () => {
  const robots = range(100, -1000000000);
  const factories = range(100).map((i) => [1000000000 - i, 1]);
  equal(within(2000, () => minimumTotalDistance(robots, factories)), 100 * (2000000000 - 99));
});
