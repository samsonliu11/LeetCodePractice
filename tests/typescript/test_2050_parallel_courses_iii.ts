import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minimumTime } from "./solution.js";

test("examples", () => {
  equal(minimumTime(3, [[1, 3], [2, 3]], [3, 2, 5]), 8);
  equal(minimumTime(5, [[1, 5], [2, 5], [3, 5], [3, 4], [4, 5]], [1, 2, 3, 4, 5]), 12);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 8);
    const rank = r.shuffle(range(n, 1));
    const relations: number[][] = [];
    for (let i = 0; i < n; i++) for (let j = i + 1; j < n; j++) if (r.bool(0.3)) relations.push([rank[i], rank[j]]);
    r.shuffle(relations);
    const time = r.ints(n, 1, 20);
    const longest = (course: number): number =>
      time[course - 1] + Math.max(0, ...relations.filter(([, after]) => after === course).map(([before]) => longest(before)));
    equal(minimumTime(n, relations, time), Math.max(...rank.map(longest)), [n, relations, time]);
  }
});

test("large", () => {
  const path = range(49999, 1).map((v) => [v, v + 1]);
  equal(within(2000, () => minimumTime(50000, path, Array(50000).fill(10000))), 5e8);
  equal(within(2000, () => minimumTime(50000, [], Array(50000).fill(10000))), 10000);
});
