import test from "node:test";

import { Random, equal, ok, sorted, tuples, within } from "./helpers.js";
import { addOperators } from "./solution.js";

function brute(num: string, target: number): string[] {
  const found: string[] = [];
  for (const operators of tuples(["", "+", "-", "*"], num.length - 1)) {
    const text = [...num].map((digit, i) => digit + (operators[i] ?? "")).join("");
    const tokens = text.split(/([+-])/);
    if (text.split(/[+*-]/).some((operand) => operand.length > 1 && operand[0] === "0")) continue;
    let value = 0n;
    for (let i = 0; i < tokens.length; i += 2) {
      const product = tokens[i].split("*").reduce((acc, factor) => acc * BigInt(factor), 1n);
      value += tokens[i - 1] === "-" ? -product : product;
    }
    if (value === BigInt(target)) found.push(text);
  }
  return found;
}

test("examples", () => {
  equal(sorted(addOperators("123", 6)), sorted(["1*2*3", "1+2+3"]));
  equal(sorted(addOperators("232", 8)), sorted(["2*3+2", "2+3*2"]));
  equal(sorted(addOperators("3456237490", 9191)), sorted([]));
});

test("random", () => {
  const r = new Random();
  for (let round = 0; round < 400; round++) {
    const num = r.string("0123459", r.int(1, 6));
    const target = r.int(-12, 30);
    equal(sorted(addOperators(num, target)), sorted(brute(num, target)), [num, target]);
  }
});

test("limits", () => {
  equal(addOperators("2147483647", 2147483647), ["2147483647"]);
  equal(sorted(addOperators("105", 5)), sorted(["1*0+5", "10-5"]));
  equal(addOperators("9999999999", 1410065407), []);
  ok(within(4000, () => addOperators("0000000000", 0)).length === 3 ** 9);
});
