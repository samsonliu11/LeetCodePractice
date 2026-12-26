import test from "node:test";

import { Random, equal, ok, within } from "./helpers.js";
import { basicCalculatorIV } from "./solution.js";

type Environment = Record<string, bigint>;

// Returns the text together with a function that evaluates the expression directly.
function expression(r: Random, depth: number): [string, (env: Environment) => bigint] {
  const size = r.int(1, 4);
  const operators = Array.from({ length: size - 1 }, () => r.pick("+-*"));
  const parts = Array.from({ length: size }, (): [string, (env: Environment) => bigint] => {
    if (depth > 0 && r.bool(0.4)) {
      const [text, run] = expression(r, depth - 1);
      return [`(${text})`, run];
    }
    if (r.bool(0.3)) {
      const value = r.int(0, 9);
      return [String(value), () => BigInt(value)];
    }
    const name = r.pick(["a", "b", "ab", "ba", "c"]);
    return [name, (env) => env[name]];
  });
  const text = parts.map(([part], i) => (i ? ` ${operators[i - 1]} ` : "") + part).join("");
  return [text, (env) => {
    let total = 0n;
    let product = parts[0][1](env);
    for (let i = 1; i < size; i++) {
      const value = parts[i][1](env);
      if (operators[i - 1] === "*") {
        product *= value;
      } else {
        total += product;
        product = operators[i - 1] === "+" ? value : -value;
      }
    }
    return total + product;
  }];
}

function checkFormat(terms: string[]): void {
  const parsed = terms.map((text) => {
    const [coefficient, ...names] = text.split("*");
    ok(/^-?[1-9]\d*$/.test(coefficient), terms);
    equal(names, [...names].sort());
    return names;
  });
  for (let i = 1; i < parsed.length; i++) {
    const [a, b] = [parsed[i - 1], parsed[i]];
    const at = a.findIndex((name, k) => name !== b[k]);
    ok(a.length > b.length || (a.length === b.length && at >= 0 && a[at] < b[at]), terms);
  }
}

test("examples", () => {
  equal(basicCalculatorIV("e + 8 - a + 5", ["e"], [1]), ["-1*a", "14"]);
  equal(basicCalculatorIV("e - 8 + temperature - pressure", ["e", "temperature"], [1, 12]), ["-1*pressure", "5"]);
  equal(basicCalculatorIV("(e + 8) * (e - 8)", [], []), ["1*e*e", "-64"]);
});

test("random expressions agree at random points", () => {
  const r = new Random();
  for (let round = 0; round < 1500; round++) {
    const [text, run] = expression(r, 2);
    const known = r.shuffle(["a", "b", "ab", "zz"]).slice(0, r.int(0, 2));
    const values = known.map(() => r.int(-3, 3));
    const terms = basicCalculatorIV(text, known, values);
    checkFormat(terms);
    for (let sample = 0; sample < 4; sample++) {
      const env: Environment = {};
      for (const name of ["a", "b", "ab", "ba", "c", "zz"]) env[name] = BigInt(r.int(-1000, 1000));
      known.forEach((name, i) => (env[name] = BigInt(values[i])));
      const actual = terms.reduce((total, term) => {
        ok(!known.some((name) => term.split("*").includes(name)), [text, terms]);
        return total + term.split("*").reduce((p, x) => p * (/[a-z]/.test(x) ? env[x] : BigInt(x)), 1n);
      }, 0n);
      equal(actual, run(env), [text, known, values]);
    }
  }
});

test("cancellation and growth", () => {
  equal(basicCalculatorIV("0", [], []), []);
  equal(basicCalculatorIV("a - a + b * 0", [], []), []);
  equal(basicCalculatorIV("(a + b) * (a - b) + b * b", [], []), ["1*a*a"]);
  equal(basicCalculatorIV("(b - a) * (a + 7) - 7 * b", [], []), ["-1*a*a", "1*a*b", "-7*a"]);
  const wide = Array(18).fill("(a + b + c)").join(" * ");
  equal(within(1500, () => basicCalculatorIV(wide, [], [])).length, 190);
  const distinct = [..."abcdefghijkl"].reduce((text, c) => `${text} * (${c} + 1)`, "1");
  equal(within(1500, () => basicCalculatorIV(distinct, [], [])).length, 4096);
});
