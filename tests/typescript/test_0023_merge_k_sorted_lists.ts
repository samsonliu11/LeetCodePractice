import test from "node:test";

import { Random, equal, list, listValues, range, sorted, within } from "./helpers.js";
import { mergeKLists } from "./solution.js";

test("examples", () => {
  equal(listValues(mergeKLists([list([1, 4, 5]), list([1, 3, 4]), list([2, 6])])), [1, 1, 2, 3, 4, 4, 5, 6]);
  equal(listValues(mergeKLists([])), []);
  equal(listValues(mergeKLists([list([])])), []);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1000; round++) {
    const lists = range(r.int(0, 7)).map(() => sorted(r.ints(r.int(0, 5), -5, 5)));
    equal(listValues(mergeKLists(lists.map(list))), sorted(lists.flat()), lists);
  }
});

test("large", () => {
  const single = range(10000).map((i) => list([10000 - i]));
  equal(listValues(within(2000, () => mergeKLists(single))), range(10000, 1));
  const long = range(20).map((i) => list(range(500).map((j) => 20 * j + i - 5000)));
  equal(listValues(within(2000, () => mergeKLists(long))), range(10000, -5000));
});
