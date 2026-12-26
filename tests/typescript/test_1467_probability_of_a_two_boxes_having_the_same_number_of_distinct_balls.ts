import test from "node:test";

import { Random, close, within } from "./helpers.js";
import { getProbability } from "./solution.js";

test("examples", () => {
  close(getProbability([1, 1]), 1.0);
  close(getProbability([2, 1, 1]), 0.66667);
  close(getProbability([1, 2, 1, 2]), 0.6);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 200; round++) {
    const balls = r.ints(r.int(1, 5), 1, 3);
    const colors = balls.flatMap((count, color) => Array<number>(count).fill(color));
    if (colors.length % 2) continue;
    let [same, total] = [0, 0];
    for (let mask = 0; mask < 1 << colors.length; mask++) {
      const first = colors.filter((_, i) => (mask >> i) & 1);
      if (2 * first.length !== colors.length) continue;
      const second = colors.filter((_, i) => !((mask >> i) & 1));
      total++;
      if (new Set(first).size === new Set(second).size) same++;
    }
    close(getProbability(balls), same / total, 1e-9, balls);
  }
});

test("large", () => {
  const probability = within(2000, () => getProbability(Array(8).fill(6)));
  // From enumerating all distributions of the colors.
  close(probability, 0.8557108876701283, 1e-12);
  close(getProbability([6, 6]), 1);
  close(getProbability([1, 1, 1, 1, 1, 1, 1, 1]), 1);
});
