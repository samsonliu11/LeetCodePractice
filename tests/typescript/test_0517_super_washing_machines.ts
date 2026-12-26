import test from "node:test";

import { Random, equal, tuples, within } from "./helpers.js";
import { findMinMoves } from "./solution.js";

function brute(machines: number[]): number {
  const total = machines.reduce((a, b) => a + b, 0);
  if (total % machines.length !== 0) return -1;
  const goal = machines.map(() => total / machines.length).join();
  let layer = new Map([[machines.join(), machines]]);
  const seen = new Set(layer.keys());
  for (let moves = 0; ; moves++) {
    if (layer.has(goal)) return moves;
    const next = new Map<string, number[]>();
    for (const state of layer.values()) {
      for (const steps of tuples([-1, 0, 1], state.length)) {
        const after = [...state];
        if (steps.some((step, i) => step !== 0 && (state[i] === 0 || i + step < 0 || i + step >= state.length))) continue;
        steps.forEach((step, i) => {
          after[i]--;
          after[i + step]++;
        });
        const key = after.join();
        if (!seen.has(key)) next.set(key, after);
        seen.add(key);
      }
    }
    layer = next;
  }
}

test("examples", () => {
  equal(findMinMoves([1, 0, 5]), 3);
  equal(findMinMoves([0, 3, 0]), 2);
  equal(findMinMoves([0, 2, 0]), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 300; round++) {
    const machines = r.ints(r.int(1, 4), 0, 4);
    equal(findMinMoves(machines), brute(machines), machines);
  }
});

test("large", () => {
  const machines = Array<number>(10000).fill(0).fill(100000, 5000);
  equal(within(2000, () => findMinMoves(machines)), 250000000);
});
