import test from "node:test";

import { equal, ok, range } from "./helpers.js";
import { crackSafe } from "./solution.js";

function check(n: number, k: number): void {
  const text = crackSafe(n, k);
  equal(text.length, k ** n + n - 1);
  const windows = new Set(range(k ** n).map((i) => text.slice(i, i + n)));
  equal(windows.size, k ** n);
  ok([...text].every((c) => c >= "0" && Number(c) < k), text);
}

test("examples", () => {
  check(1, 2);
  check(2, 2);
});

test("every legal input", () => {
  for (let n = 1; n <= 4; n++) for (let k = 1; k <= 10; k++) if (k ** n <= 4096) check(n, k);
});
