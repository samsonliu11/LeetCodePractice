import test from "node:test";

import { Random, equal, permutations, range, within } from "./helpers.js";
import { scheduleCourse } from "./solution.js";

test("examples", () => {
  equal(scheduleCourse([[100, 200], [200, 1300], [1000, 1250], [2000, 3200]]), 3);
  equal(scheduleCourse([[1, 2]]), 1);
  equal(scheduleCourse([[3, 2], [4, 3]]), 0);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const courses = range(r.int(1, 6)).map(() => [r.int(1, 8), r.int(1, 20)]);
    let best = 0;
    for (const order of permutations(courses)) {
      let days = 0;
      let count = 0;
      for (const [duration, lastDay] of order) {
        days += duration;
        if (days > lastDay) break;
        count++;
      }
      best = Math.max(best, count);
    }
    equal(scheduleCourse(courses), best, courses);
  }
});

test("large", () => {
  const courses = range(10000, 1).map((day) => [10001 - day, day]);
  // The shortest course lasts 1 day and all can end by day 10000, so take 1 + 2 + ... + 140 = 9870 days.
  const relaxed = courses.map(([duration]) => [duration, 10000]);
  equal(within(2000, () => scheduleCourse(relaxed)), 140);
  equal(within(2000, () => scheduleCourse(range(10000, 1).map((day) => [1, day]))), 10000);
});
