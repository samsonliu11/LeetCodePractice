import test from "node:test";

import { Random, equal, range, within } from "./helpers.js";
import { minOperationsToFlip } from "./solution.js";

function evaluate(text: string): string {
  let previous = "";
  while (previous !== text) {
    previous = text;
    text = text.replace(/\(([01])\)/g, "$1").replace(/(^|\()([01])([&|])([01])/, (_, open, a, op, b) =>
      open + (op === "&" ? a & b : a | b));
  }
  return text;
}

function brute(expression: string): number {
  const other: Record<string, string> = { "0": "1", "1": "0", "&": "|", "|": "&" };
  const places = range(expression.length).filter((i) => expression[i] in other);
  const target = other[evaluate(expression)];
  let best = Infinity;
  for (let mask = 1; mask < 1 << places.length; mask++) {
    const changes = mask.toString(2).replace(/0/g, "").length;
    if (changes >= best) continue;
    const chars = [...expression];
    places.forEach((place, i) => {
      if ((mask >> i) & 1) chars[place] = other[chars[place]];
    });
    if (evaluate(chars.join("")) === target) best = changes;
  }
  return best;
}

function expression(r: Random, leaves: number): string {
  if (leaves === 1) return r.bool(0.15) ? `(${r.pick("01")})` : r.pick("01");
  const left = r.int(1, leaves - 1);
  const [a, b] = [expression(r, left), expression(r, leaves - left)];
  return `${r.bool() ? a : `(${a})`}${r.pick("&|")}${leaves - left === 1 ? b : `(${b})`}`;
}

test("examples", () => {
  equal(minOperationsToFlip("1&(0|1)"), 1);
  equal(minOperationsToFlip("(0&0)&(0&0&0)"), 3);
  equal(minOperationsToFlip("(0|(1|0&1))"), 1);
});

test("random against every set of changes", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const text = expression(r, r.int(1, 5));
    equal(minOperationsToFlip(text), brute(text), text);
  }
});

test("large", () => {
  within(400, () => {
    equal(minOperationsToFlip("(".repeat(49999) + "1" + ")".repeat(49999)), 1);
    equal(minOperationsToFlip("(1&".repeat(33333) + "1" + ")".repeat(33333)), 1);
    // Only the last operator and operand have to change.
    equal(minOperationsToFlip("0" + "&0".repeat(49999)), 2);
    // A balanced tree of zeros joined by "&" needs one more change per level.
    let text = "0";
    for (let level = 0; level < 14; level++) text = `(${text})&(${text})`;
    equal(minOperationsToFlip(text), 15);
  });
});
