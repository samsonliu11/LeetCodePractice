import test from "node:test";

import { Random, equal } from "./helpers.js";
import { evaluate } from "./solution.js";

test("examples", () => {
  equal(evaluate("(let x 2 (mult x (let x 3 y 4 (add x y))))"), 14);
  equal(evaluate("(let x 3 x 2 x)"), 2);
  equal(evaluate("(let x 1 y 2 x (add x y) (add x y))"), 5);
});

function program(r: Random, depth: number, scope: ReadonlyMap<string, number>): [string, number] {
  const kind = depth === 0 ? "leaf" : r.pick(["leaf", "add", "mult", "let", "let"]);
  if (kind === "leaf") {
    if (scope.size > 0 && r.bool(0.7)) return r.pick([...scope]);
    const value = r.int(-4, 4);
    return [String(value), value];
  }
  if (kind !== "let") {
    const [a, x] = program(r, depth - 1, scope);
    const [b, y] = program(r, depth - 1, scope);
    return [`(${kind} ${a} ${b})`, kind === "add" ? x + y : x * y];
  }
  const inner = new Map(scope);
  let text = "(let";
  for (let pairs = r.int(1, 3); pairs > 0; pairs--) {
    const name = r.pick(["x", "y", "a1", "letter", "addx"]);
    const [body, value] = program(r, depth - 1, inner);
    inner.set(name, value);
    text += ` ${name} ${body}`;
  }
  const [body, value] = program(r, depth - 1, inner);
  return [`${text} ${body})`, value];
}

test("random programs with known values", () => {
  const r = new Random();
  let checked = 0;
  while (checked < 3000) {
    const [text, value] = program(r, r.int(1, 4), new Map());
    if (text.length > 2000 || Math.abs(value) > 1e6) continue;
    checked++;
    equal(evaluate(text), value || 0, text);
  }
});

test("deep nesting", () => {
  equal(evaluate("(add 1 ".repeat(249) + "1" + ")".repeat(249)), 250);
  equal(evaluate("(let x 1 " + "(let x (add x x) ".repeat(30) + "x" + ")".repeat(31)), 2 ** 30);
  equal(evaluate("(add 2147483647 -2147483648)"), -1);
});
