import test from "node:test";

import { Random, equal, range, tuples, within } from "./helpers.js";
import { makeArrayIncreasing } from "./solution.js";

test("examples", () => {
  equal(makeArrayIncreasing([1, 5, 3, 6, 7], [1, 3, 2, 4]), 1);
  equal(makeArrayIncreasing([1, 5, 3, 6, 7], [4, 3, 1]), 2);
  equal(makeArrayIncreasing([1, 5, 3, 6, 7], [1, 6, 3, 3]), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const arr1 = r.ints(r.int(1, 5), 0, 8);
    const arr2 = r.ints(r.int(1, 5), 0, 8);
    let best = Infinity;
    for (const picks of tuples(range(arr2.length + 1), arr1.length)) {
      const result = arr1.map((value, i) => arr2[picks[i]] ?? value);
      if (result.every((value, i) => i === 0 || result[i - 1] < value)) {
        best = Math.min(best, picks.filter((pick) => pick < arr2.length).length);
      }
    }
    equal(makeArrayIncreasing(arr1, arr2), best === Infinity ? -1 : best, [arr1, arr2]);
  }
});

test("large", () => {
  const n = 2000;
  equal(within(2000, () => makeArrayIncreasing(range(n).map((i) => n - i), range(n).map((i) => 1e9 - i))), n - 1);
  equal(within(2000, () => makeArrayIncreasing(Array(n).fill(5), Array(n).fill(6))), -1);
});
