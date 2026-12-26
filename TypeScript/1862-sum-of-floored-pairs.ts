// Time: O(n + V log V) for values up to V
// Space: O(V)
// Topic: Math, Prefix Sum, Number Theory
function sumOfFlooredPairs(nums: number[]): number {
  const limit = nums.reduce((a, b) => Math.max(a, b));
  const counts = new Int32Array(limit + 1);
  for (const value of nums) counts[value]++;
  // atLeast[v] is the number of values v or larger.
  const atLeast = new Int32Array(limit + 2);
  for (let value = limit; value >= 0; value--) atLeast[value] = atLeast[value + 1] + counts[value];

  // A pair contributes one for every multiple of the divisor up to the dividend. The sum stays
  // below n^2 * V = 10^15.
  let total = 0;
  for (let divisor = 1; divisor <= limit; divisor++) {
    if (counts[divisor] === 0) continue;
    let quotients = 0;
    for (let multiple = divisor; multiple <= limit; multiple += divisor) quotients += atLeast[multiple];
    total += quotients * counts[divisor];
  }
  return total % 1_000_000_007;
}
