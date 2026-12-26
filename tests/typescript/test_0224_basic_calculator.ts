import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { calculate } from "./solution.js";

test("examples", () => {
  equal(calculate("1 + 1"), 2);
  equal(calculate(" 2-1 + 2 "), 3);
  equal(calculate("(1+(4+5+2)-3)+(6+8)"), 23);
});

function expression(r: Random, depth: number): [string, number] {
  const space = (): string => " ".repeat(r.int(0, 1));
  let text = "";
  let value = 0;
  const terms = r.int(1, 4);
  for (let i = 0; i < terms; i++) {
    const minus = i === 0 ? r.bool(0.2) : r.bool();
    const [body, amount] =
      depth > 0 && r.bool(0.4) ? expression(r, depth - 1) : [String(r.int(0, 300)), Number.NaN];
    const nested = Number.isNaN(amount);
    text += (minus ? "-" : i ? "+" : "") + space() + (nested ? body : `(${body})`) + space();
    value += (minus ? -1 : 1) * (nested ? Number(body) : amount);
  }
  return [text, value];
}

test("random expressions with known values", () => {
  const r = new Random();
  for (let round = 0; round < 3000; round++) {
    const [text, value] = expression(r, 5);
    equal(calculate(text), value, text);
  }
});

test("large", () => {
  within(300, () => {
    equal(calculate("-(".repeat(99999) + "7" + ")".repeat(99999)), -7);
    equal(calculate("2147483647"), 2147483647);
    equal(calculate("-2147483647 - 1"), -2147483648);
    equal(calculate("1" + "-1".repeat(149999)), -149998);
  });
});
