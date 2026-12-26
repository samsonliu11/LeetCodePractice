import test from "node:test";

import { Random, equal, permutations, range, within } from "./helpers.js";
import { shortestPathAllKeys } from "./solution.js";

function brute(grid: string[], keys: number): number {
  // Shortest walks for every order of the keys, opening only locks whose keys come earlier.
  const find = (letter: string): number[] => {
    const row = grid.findIndex((line) => line.includes(letter));
    return [row, grid[row].indexOf(letter)];
  };
  const distance = (from: number[], to: number[], held: string): number => {
    const steps = new Map([[from.join(), 0]]);
    for (const [key, count] of steps) {
      if (key === to.join()) return count;
      const [i, j] = key.split(",").map(Number);
      for (const [a, b] of [[i + 1, j], [i - 1, j], [i, j + 1], [i, j - 1]]) {
        const cell = grid[a]?.[b] ?? "#";
        if (cell === "#" || (/[A-Z]/.test(cell) && !held.includes(cell.toLowerCase()))) continue;
        if (!steps.has(`${a},${b}`)) steps.set(`${a},${b}`, count + 1);
      }
    }
    return Infinity;
  };
  let best = Infinity;
  for (const order of permutations([..."abcdef".slice(0, keys)])) {
    const total = order.reduce((sum, key, i) => sum + distance(find(order[i - 1] ?? "@"), find(key), order.slice(0, i).join("")), 0);
    best = Math.min(best, total);
  }
  return best === Infinity ? -1 : best;
}

test("examples", () => {
  equal(shortestPathAllKeys(["@.a..", "###.#", "b.A.B"]), 8);
  equal(shortestPathAllKeys(["@..aA", "..B#.", "....b"]), 6);
  equal(shortestPathAllKeys(["@Aa"]), -1);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const keys = r.int(1, 3);
    const [rows, cols] = [r.int(2, 5), r.int(4, 5)];
    const special = [..."@", ..."abc".slice(0, keys), ..."ABC".slice(0, keys)];
    const cells = r.shuffle([...special, ...range(rows * cols - special.length).map(() => r.pick("..#"))]);
    const grid = range(rows).map((i) => cells.slice(i * cols, (i + 1) * cols).join(""));
    equal(shortestPathAllKeys(grid), brute(grid, keys), grid);
  }
});

test("large", () => {
  const rows = range(30).map(() => ".".repeat(30));
  rows[0] = "@FEDCBA" + ".".repeat(23);
  rows[29] = "a.b.c.d.e.f" + ".".repeat(19);
  equal(within(2000, () => shortestPathAllKeys(rows)), 29 + 10);
});
