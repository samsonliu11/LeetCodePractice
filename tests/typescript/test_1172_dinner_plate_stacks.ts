import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { DinnerPlates } from "./solution.js";

test("examples", () => {
  const target = new DinnerPlates(2);
  target.push(1);
  target.push(2);
  target.push(3);
  target.push(4);
  target.push(5);
  equal(target.popAtStack(0), 2);
  target.push(20);
  target.push(21);
  equal(target.popAtStack(0), 20);
  equal(target.popAtStack(2), 21);
  equal(target.pop(), 5);
  equal(target.pop(), 4);
  equal(target.pop(), 3);
  equal(target.pop(), 1);
  equal(target.pop(), -1);
});

test("random operation sequences", () => {
  const r = new Random();
  for (let round = 0; round < 500; round++) {
    const capacity = r.int(1, 3);
    const plates = new DinnerPlates(capacity);
    const stacks = range(100).map((): number[] => []);
    for (let i = 0; i < 80; i++) {
      const action = r.int(0, 4);
      if (action <= 2) {
        const value = r.int(1, 20000);
        plates.push(value);
        stacks.find((stack) => stack.length < capacity)?.push(value);
      } else if (action === 3) {
        equal(plates.pop(), stacks.findLast((stack) => stack.length > 0)?.pop() ?? -1);
      } else {
        const index = r.int(0, 12);
        equal(plates.popAtStack(index), stacks[index].pop() ?? -1);
      }
    }
  }
});

test("large", () => {
  within(2000, () => {
    const plates = new DinnerPlates(1);
    let mismatches = 0;
    for (let i = 0; i < 50000; i++) plates.push(i + 1);
    for (let i = 0; i < 49999; i++) if (plates.popAtStack(i) !== i + 1) mismatches++;
    if (plates.pop() !== 50000 || plates.pop() !== -1) mismatches++;
    for (let i = 0; i < 50000; i++) plates.push(i);
    for (let i = 49999; i >= 0; i--) if (plates.pop() !== i) mismatches++;
    equal(mismatches, 0);
  });
});
