import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { FreqStack } from "./solution.js";

test("examples", () => {
  const target = new FreqStack();
  target.push(5);
  target.push(7);
  target.push(5);
  target.push(7);
  target.push(4);
  target.push(5);
  equal(target.pop(), 5);
  equal(target.pop(), 7);
  equal(target.pop(), 5);
  equal(target.pop(), 4);
});

test("random operation sequences", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const stack = new FreqStack();
    const items: number[] = [];
    for (let i = 0; i < 60; i++) {
      if (items.length === 0 || r.bool(0.6)) {
        const value = r.pick([0, 1, 2, 3, 1e9]);
        items.push(value);
        stack.push(value);
        continue;
      }
      const count = (value: number): number => items.filter((other) => other === value).length;
      const most = Math.max(...items.map(count));
      const at = items.findLastIndex((value) => count(value) === most);
      equal(stack.pop(), items.splice(at, 1)[0]);
    }
  }
});

test("large", () => {
  within(2000, () => {
    const stack = new FreqStack();
    for (let i = 0; i < 10000; i++) stack.push(i % 100);
    for (let i = 9999; i >= 0; i--) equal(stack.pop(), i % 100);
  });
});
