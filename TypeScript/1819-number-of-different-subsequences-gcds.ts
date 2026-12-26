// Time: O(n + V log V) for values up to V
// Space: O(V)
// Topic: Math, Number Theory
function countDifferentSubsequenceGCDs(nums: number[]): number {
  const limit = nums.reduce((a, b) => Math.max(a, b));
  const present = new Uint8Array(limit + 1);
  for (const value of nums) present[value] = 1;
  let count = 0;
  for (let divisor = 1; divisor <= limit; divisor++) {
    // The divisor is reached exactly if all of its multiples together have no larger gcd.
    let common = 0;
    for (let multiple = divisor; multiple <= limit && common !== divisor; multiple += divisor) {
      if (!present[multiple]) continue;
      let value = multiple;
      while (value > 0) [common, value] = [value, common % value];
    }
    if (common === divisor) count++;
  }
  return count;
}
