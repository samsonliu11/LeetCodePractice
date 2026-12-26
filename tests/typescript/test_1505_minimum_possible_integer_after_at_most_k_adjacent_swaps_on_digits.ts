import test from "node:test";

import { Random, equal, sorted, within } from "./helpers.js";
import { minInteger } from "./solution.js";

function brute(num: string, k: number): string {
  let reached = new Set([num]);
  for (let step = 0; step < k; step++) {
    const next = new Set(reached);
    for (const text of reached) {
      for (let i = 1; i < text.length; i++) next.add(text.slice(0, i - 1) + text[i] + text[i - 1] + text.slice(i + 1));
    }
    if (next.size === reached.size) break;
    reached = next;
  }
  return sorted([...reached].map((text) => JSON.stringify(text)))[0].slice(1, -1);
}

test("examples", () => {
  equal(minInteger("4321", 4), "1342");
  equal(minInteger("100", 1), "010");
  equal(minInteger("36789", 1000), "36789");
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const num = r.pick("123456789") + r.string(r.pick(["0123456789", "012"]), r.int(0, 5));
    const k = r.int(1, 12);
    const expected = brute(num, k);
    equal(minInteger(num, k), expected, [num, k]);
  }
});

test("large", () => {
  const n = 30000;
  equal(within(2000, () => minInteger("9" + "0".repeat(n - 1), 1e9)), "0".repeat(n - 1) + "9");
  equal(within(2000, () => minInteger("987654321".repeat(3333), 1e9)), [..."123456789"].map((d) => d.repeat(3333)).join(""));
  equal(within(2000, () => minInteger("9".repeat(n - 1) + "1", 1)), "9".repeat(n - 2) + "19");
});
