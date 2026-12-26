import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minNumberOfSemesters } from "./solution.js";

function brute(n: number, relations: number[][], k: number): number {
  let layer = new Set([0]);
  for (let count = 0; ; count++) {
    if (layer.has((1 << n) - 1)) return count;
    const next = new Set<number>();
    for (const done of layer) {
      for (let taken = 1; taken < 1 << n; taken++) {
        const courses = range(n).filter((i) => (taken >> i) & 1);
        if ((taken & done) !== 0 || courses.length > k) continue;
        const ready = courses.every((i) => relations.every(([before, after]) => after !== i + 1 || (done >> (before - 1)) & 1));
        if (ready) next.add(done | taken);
      }
    }
    layer = next;
  }
}

test("examples", () => {
  equal(minNumberOfSemesters(4, [[2, 1], [3, 1], [1, 4]], 2), 3);
  equal(minNumberOfSemesters(5, [[2, 1], [3, 1], [4, 1], [1, 5]], 2), 4);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 200; round++) {
    const n = r.int(1, 6);
    const labels = r.shuffle(range(n, 1));
    const density = r.pick([0.2, 0.5]);
    const relations = range(n).flatMap((i) => range(i).filter(() => r.bool(density)).map((j) => [labels[j], labels[i]]));
    const k = r.int(1, n);
    equal(minNumberOfSemesters(n, relations, k), brute(n, relations, k), [n, relations, k]);
  }
});

test("large", () => {
  for (let k = 1; k <= 15; k++) equal(within(2000, () => minNumberOfSemesters(15, [], k)), Math.ceil(15 / k), k);
  equal(minNumberOfSemesters(15, range(15).flatMap((i) => range(i).map((j) => [j + 1, i + 1])), 15), 15);
  // The chain 14 -> 15 has to start in time although all of the other courses are open, too.
  equal(minNumberOfSemesters(15, [[14, 15], [13, 14]], 5), 3);
});
