import test from "node:test";

import { Random, equal, tuples } from "./helpers.js";
import { isNumber } from "./solution.js";

const GRAMMAR = /^[+-]?(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?$/;

test("examples", () => {
  equal(isNumber("0"), true);
  equal(isNumber("e"), false);
  equal(isNumber("."), false);
});

test("statement samples", () => {
  const valid = ["2", "0089", "-0.1", "+3.14", "4.", "-.9", "2e10", "-90E3", "3e+7", "+6e-1", "53.5e93", "-123.456e789"];
  for (const s of valid) equal(isNumber(s), true, s);
  for (const s of ["abc", "1a", "1e", "e3", "99e2.5", "--6", "-+3", "95a54e53"]) equal(isNumber(s), false, s);
});

test("every short string", () => {
  for (let length = 1; length <= 6; length++) {
    for (const chars of tuples([..."0.+eI"], length)) {
      const s = chars.join("");
      equal(isNumber(s), GRAMMAR.test(s), s);
    }
  }
});

test("random long strings", () => {
  const r = new Random();
  for (let round = 0; round < 20000; round++) {
    const s = r.string("0123456789012345678901.+-eE", r.int(7, 20));
    equal(isNumber(s), GRAMMAR.test(s), s);
  }
});
