import test from "node:test";

import { Random, equal, ok, permutations, range, within } from "./helpers.js";
import { sortItems } from "./solution.js";

function valid(order: number[], group: number[], before: number[][]): boolean {
  const position = new Map(order.map((item, i) => [item, i]));
  const at = (item: number): number => position.get(item) ?? -1;
  if (position.size !== group.length || order.length !== group.length) return false;
  if (before.some((list, item) => list.some((earlier) => at(earlier) > at(item)))) return false;
  const closed = new Set<number>();
  return order.every((item, i) => {
    if (i > 0 && group[order[i - 1]] !== group[item]) closed.add(group[order[i - 1]]);
    return group[item] < 0 || !closed.has(group[item]);
  });
}

test("examples", () => {
  const group = [-1, -1, 1, 0, 0, 1, 0, -1];
  const before = [[], [6], [5], [6], [3, 6], [], [], []];
  ok(valid(sortItems(8, 2, group, before), group, before));
  equal(sortItems(8, 2, group, [[], [6], [5], [6], [3], [], [4], []]), []);
});

test("random against all orders", () => {
  const r = new Random();
  let solvable = 0;
  for (let round = 0; round < 1200; round++) {
    const n = r.int(1, 6);
    const m = r.int(1, n);
    const group = r.ints(n, -1, m - 1);
    const rank = r.shuffle(range(n));
    const before = range(n).map((i) =>
      range(n).filter((j) => j !== i && r.bool(0.25) && (rank[j] < rank[i] || r.bool(0.1))));
    const order = sortItems(n, m, group, before);
    if (order.length) {
      solvable++;
      ok(valid(order, group, before), [group, before, order]);
    } else {
      ok(![...permutations(range(n))].some((other) => valid(other, group, before)), [group, before]);
    }
  }
  ok(solvable > 200 && solvable < 1100, solvable);
});

test("large", () => {
  const n = 30000;
  const chain = range(n).map((i) => (i ? [i - 1] : []));
  equal(within(2000, () => sortItems(n, n, range(n), chain)), range(n));
  equal(within(2000, () => sortItems(n, 1, Array(n).fill(0), chain)), range(n));
  equal(within(2000, () => sortItems(n, 2, range(n).map((i) => i % 2), chain)), []);
});
