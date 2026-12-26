import test from "node:test";

import { equal, range, within } from "./helpers.js";
import { abbreviateProduct } from "./solution.js";

test("examples", () => {
  equal(abbreviateProduct(1, 4), "24e0");
  equal(abbreviateProduct(2, 11), "399168e2");
  equal(abbreviateProduct(371, 375), "7219856259e3");
});

test("small ranges", () => {
  for (let left = 1; left <= 60; left++) {
    let product = 1n;
    for (let right = left; right <= 60; right++) {
      product *= BigInt(right);
      const zeros = /0*$/.exec(String(product))?.[0].length ?? 0;
      const kept = String(product / 10n ** BigInt(zeros));
      equal(abbreviateProduct(left, right), `${kept.length > 10 ? kept.replace(/^(.{5}).*(.{5})$/, "$1...$2") : kept}e${zeros}`);
    }
  }
});

test("large", () => {
  // Independent leading digits from logarithms and trailing digits from modular arithmetic.
  const logarithm = range(10000, 1).reduce((sum, x) => sum + Math.log10(x), 0);
  const prefix = Math.floor(10 ** (logarithm - Math.floor(logarithm) + 4));
  let [suffix, twos] = [1n, 0];
  for (let x of range(10000, 1)) {
    for (; x % 2 === 0; x /= 2) twos++;
    for (; x % 5 === 0; x /= 5) twos--;
    suffix = (suffix * BigInt(x)) % 100000n;
  }
  suffix = (suffix * 2n ** BigInt(twos)) % 100000n;
  equal(within(2000, () => abbreviateProduct(1, 10000)), `${prefix}...${String(suffix).padStart(5, "0")}e2499`);
  equal(abbreviateProduct(10000, 10000), "1e4");
});
