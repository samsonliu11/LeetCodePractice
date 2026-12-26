import test from "node:test";

import { Random, equal, range, sorted, within } from "./helpers.js";
import { RangeModule } from "./solution.js";

test("examples", () => {
  const target = new RangeModule();
  target.addRange(10, 20);
  target.removeRange(14, 16);
  equal(target.queryRange(10, 14), true);
  equal(target.queryRange(13, 15), false);
  equal(target.queryRange(16, 17), true);
});

test("random operation sequences", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const module = new RangeModule();
    const tracked = Array<boolean>(20).fill(false);
    for (let i = 0; i < 60; i++) {
      const [left, right] = sorted(r.shuffle(range(20)).slice(0, 2));
      const action = r.int(0, 3);
      if (action === 0) module.removeRange(left, right);
      else if (action === 1) module.addRange(left, right);
      if (action < 2) tracked.fill(action === 1, left, right);
      else equal(module.queryRange(left, right), tracked.slice(left, right).every(Boolean));
    }
  }
});

test("large", () => {
  within(2000, () => {
    const module = new RangeModule();
    for (let i = 5000; i > 0; i--) module.addRange(100000 * i, 100000 * i + 1);
    equal(module.queryRange(100000, 100001), true);
    equal(module.queryRange(100000, 100002), false);
    module.addRange(1, 1e9);
    module.removeRange(500, 501);
    equal([module.queryRange(1, 500), module.queryRange(499, 502), module.queryRange(501, 1e9)], [true, false, true]);
  });
});
