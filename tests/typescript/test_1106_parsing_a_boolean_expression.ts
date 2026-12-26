import test from "node:test";

import { Random, equal, within } from "./helpers.js";
import { parseBoolExpr } from "./solution.js";

test("examples", () => {
  equal(parseBoolExpr("&(|(f))"), false);
  equal(parseBoolExpr("|(f,f,f,t)"), true);
  equal(parseBoolExpr("!(&(f,t))"), true);
});

function expression(r: Random, depth: number): [string, boolean] {
  if (depth === 0 || r.bool(0.2)) return r.bool() ? ["t", true] : ["f", false];
  const operator = r.pick("!&|");
  const parts = Array.from({ length: operator === "!" ? 1 : r.int(1, 4) }, () => expression(r, depth - 1));
  const values = parts.map(([, value]) => value);
  const text = `${operator}(${parts.map(([part]) => part).join(",")})`;
  return [text, operator === "!" ? !values[0] : operator === "&" ? values.every(Boolean) : values.some(Boolean)];
}

test("random expressions with known values", () => {
  const r = new Random();
  for (let round = 0; round < 5000; round++) {
    const [text, value] = expression(r, 4);
    equal(parseBoolExpr(text), value, text);
  }
});

test("large", () => {
  within(200, () => {
    equal(parseBoolExpr("!(".repeat(6666) + "t" + ")".repeat(6666)), true);
    equal(parseBoolExpr("!(".repeat(6665) + "t" + ")".repeat(6665)), false);
    equal(parseBoolExpr("&(" + "t,".repeat(9998) + "f)"), false);
  });
});
