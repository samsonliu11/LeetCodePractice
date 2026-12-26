import test from "node:test";

import { Random, equal, ok } from "./helpers.js";
import { isRationalEqual } from "./solution.js";

// Euclid's algorithm on the numerator and denominator gives the unique reduced fraction.
function reduced(text: string): string {
  const [, integer, fixed = "", period = ""] = /^(\d+)(?:\.(\d*)(?:\((\d+)\))?)?$/.exec(text) ?? [];
  const scale = 10n ** BigInt(fixed.length);
  const nines = period === "" ? 1n : 10n ** BigInt(period.length) - 1n;
  const top = BigInt(integer) * scale * nines + BigInt(fixed || "0") * nines + BigInt(period || "0");
  let [a, b] = [top, scale * nines];
  while (b > 0n) [a, b] = [b, a % b];
  return `${top / a}/${(scale * nines) / a}`;
}

test("examples", () => {
  equal(isRationalEqual("0.(52)", "0.5(25)"), true);
  equal(isRationalEqual("0.1666(6)", "0.166(66)"), true);
  equal(isRationalEqual("0.9(9)", "1."), true);
});

test("random", () => {
  const r = new Random();
  let same = 0;
  const number = (): string => {
    const integer = r.pick(["0", "1", "9", "10"]);
    const digits = r.pick(["09", "9", "12", "0123456789"]);
    if (r.bool(0.1)) return integer;
    const fixed = r.string(digits, r.int(0, 4));
    return `${integer}.${fixed}${r.bool(0.8) ? `(${r.string(digits, r.int(1, 4))})` : ""}`;
  };
  for (let round = 0; round < 20000; round++) {
    const [s, t] = [number(), number()];
    const expected = reduced(s) === reduced(t);
    if (expected) same++;
    equal(isRationalEqual(s, t), expected, [s, t]);
  }
  ok(same > 100, same);
});

test("close but different", () => {
  equal(isRationalEqual("9999.9999(9998)", "9999.9999(9999)"), false);
  equal(isRationalEqual("9999.9999(9999)", "10000"), true);
  equal(isRationalEqual("0.(0)", "0."), true);
  equal(isRationalEqual("0.1212(1212)", "0.(12)"), true);
  equal(isRationalEqual("1234.1234(1234)", "1234.(1234)"), true);
  equal(isRationalEqual("1234.1234(1235)", "1234.(1234)"), false);
});
