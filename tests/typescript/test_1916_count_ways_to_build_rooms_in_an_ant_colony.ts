import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { waysToBuildRooms } from "./solution.js";

function brute(prevRoom: number[]): number {
  const n = prevRoom.length;
  const count = (built: number): number => {
    if (built === (1 << n) - 1) return 1;
    let total = 0;
    for (let room = 1; room < n; room++) {
      if (!((built >> room) & 1) && (built >> prevRoom[room]) & 1) total += count(built | (1 << room));
    }
    return total;
  };
  return count(1);
}

test("examples", () => {
  equal(waysToBuildRooms([-1, 0, 1]), 1);
  equal(waysToBuildRooms([-1, 0, 0, 1, 2]), 6);
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const prevRoom = r.parents(r.int(2, 8));
    equal(waysToBuildRooms(prevRoom), brute(prevRoom), prevRoom);
  }
});

test("large", () => {
  const n = 100000;
  equal(within(2000, () => waysToBuildRooms(range(n, -1))), 1);
  let factorial = 1n;
  for (let i = 1; i < n; i++) factorial = (factorial * BigInt(i)) % 1000000007n;
  equal(within(2000, () => waysToBuildRooms([-1, ...Array<number>(n - 1).fill(0)])), Number(factorial));
});
