import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { earliestSecondToMarkIndices } from "./solution.js";

function brute(nums: number[], changeIndices: number[]): number {
  // A marked index is stored as -1.
  let states = new Map([[nums.join(), nums]]);
  for (const [i, change] of changeIndices.entries()) {
    const next = new Map(states);
    const add = (state: number[], index: number, value: number): void => {
      const after = state.with(index, value);
      next.set(after.join(), after);
    };
    for (const state of states.values()) {
      if (state[change - 1] > 0) add(state, change - 1, 0);
      state.forEach((value, index) => value >= 0 && add(state, index, value - 1));
    }
    states = next;
    if (states.has(nums.map(() => -1).join())) return i + 1;
  }
  return -1;
}

test("examples", () => {
  equal(earliestSecondToMarkIndices([3, 2, 3], [1, 3, 2, 2, 2, 2, 3]), 6);
  equal(earliestSecondToMarkIndices([0, 0, 1, 2], [1, 2, 1, 2, 1, 2, 1, 2]), 7);
  equal(earliestSecondToMarkIndices([1, 2, 3], [1, 2, 3]), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 4);
    const nums = r.ints(n, 0, r.pick([1, 3, 6]));
    const changeIndices = r.ints(r.int(1, 10), 1, n);
    equal(earliestSecondToMarkIndices(nums, changeIndices), brute(nums, changeIndices), [nums, changeIndices]);
  }
});

test("large", () => {
  const n = 2500;
  const indices = [...range(n, 1), ...range(n, 1)];
  equal(within(2000, () => earliestSecondToMarkIndices(Array(n).fill(1e9), indices)), 5000);
  equal(within(2000, () => earliestSecondToMarkIndices(Array(5000).fill(1e9), range(5000, 1))), -1);
  equal(within(2000, () => earliestSecondToMarkIndices(Array(5000).fill(0), Array(5000).fill(1))), 5000);
});
