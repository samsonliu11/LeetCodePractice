import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { findAnswer } from "./solution.js";

test("examples", () => {
  equal(findAnswer([-1, 0, 0, 1, 1, 2], "aababa"), [true, true, false, true, true, true]);
  equal(findAnswer([-1, 0, 0, 0, 0], "aabcb"), [true, true, true, true, true]);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 2000; round++) {
    const n = r.int(1, 12);
    const parent = r.parents(n, r.int(1, n));
    const s = r.string(r.pick(["a", "ab", "aaab"]), n);
    const write = (v: number): string => range(n).filter((child) => parent[child] === v).map(write).join("") + s[v];
    const expected = range(n).map((v) => write(v) === [...write(v)].reverse().join(""));
    equal(findAnswer(parent, s), expected, [parent, s]);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => findAnswer(range(n, -1), "a".repeat(n))), Array(n).fill(true));
  equal(within(2000, () => findAnswer([-1, ...Array<number>(n - 1).fill(0)], "a" + "b".repeat(n - 1)))[0], false);
});
