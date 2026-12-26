import test from "node:test";

import { Random, equal, ok, range, within } from "./helpers.js";
import { palindromePath } from "./solution.js";

test("examples", () => {
  equal(palindromePath(3, [[0, 1], [1, 2]], "aac", ["query 0 2", "update 1 b", "query 0 2"]), [true, false]);
  equal(palindromePath(4, [[0, 1], [0, 2], [0, 3]], "abca", ["query 1 2", "update 0 b", "query 2 3", "update 3 a", "query 1 3"]), [false, false, true]);
});

test("random", () => {
  const r = new Random();
  let positive = 0;
  let total = 0;
  for (let round = 0; round < 1500; round++) {
    const n = r.int(1, 12);
    const edges = r.tree(n, r.int(1, n));
    const s = r.string("abz", n);
    const queries = range(r.int(1, 14)).map(() =>
      r.bool(0.4) ? `update ${r.int(0, n - 1)} ${r.pick("abz")}` : `query ${r.int(0, n - 1)} ${r.int(0, n - 1)}`);
    const letters = [...s];
    const path = (v: number, to: number, from: number): string | null => {
      if (v === to) return letters[v];
      for (const [a, b] of edges) {
        const next = a === v ? b : b === v ? a : from;
        const rest = next === from ? null : path(next, to, v);
        if (rest) return letters[v] + rest;
      }
      return null;
    };
    const expected: boolean[] = [];
    for (const query of queries) {
      const [type, a, b] = query.split(" ");
      if (type === "update") letters[Number(a)] = b;
      else expected.push([..."abz"].filter((c) => (path(Number(a), Number(b), -1) ?? "").split(c).length % 2 === 0).length <= 1);
    }
    total += expected.length;
    positive += expected.filter(Boolean).length;
    equal(palindromePath(n, edges, s, queries), expected, [edges, s, queries]);
  }
  ok(positive > total * 0.2 && positive < total * 0.9, [positive, total]);
});

test("large", () => {
  const n = 50000;
  const path = range(n - 1).map((v) => [v, v + 1]);
  const queries = range(50000).map((i) => (i % 2 ? `query 0 ${n - 1}` : `update ${i} b`));
  const answer = within(2000, () => palindromePath(n, path, "a".repeat(n), queries));
  // After j + 1 updates both letters are odd or both are even.
  equal(answer, range(25000).map((j) => (j + 1) % 2 === 0));
  const r = new Random(1);
  equal(within(2000, () => palindromePath(n, r.tree(n), "q".repeat(n), queries.filter((q) => q[0] === "q"))), Array(25000).fill(true));
});
