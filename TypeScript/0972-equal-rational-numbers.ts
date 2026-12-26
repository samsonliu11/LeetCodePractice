// Time: O(L) digits
// Space: O(L)
// Topic: Math, String
function isRationalEqual(s: string, t: string): boolean {
  // Exact fraction [numerator, denominator]; products exceed 2^53, hence bigint.
  const parse = (text: string): bigint[] => {
    const [integer, decimals = ""] = text.split(".");
    const [fixed, repeating = "0)"] = decimals.split("(");
    const period = repeating.slice(0, -1);
    // Shifting by one period and subtracting cancels the infinite tail.
    const numerator = BigInt(integer + fixed + period) - BigInt(integer + fixed);
    const denominator = (10n ** BigInt(period.length) - 1n) * 10n ** BigInt(fixed.length);
    return [numerator, denominator];
  };
  const [a, b] = parse(s);
  const [c, d] = parse(t);
  return a * d === c * b;
}
