// Time: O(n + log(max(nums)))
// Space: O(1)
// Topic: Math, Number Theory
function isGoodArray(nums: number[]): boolean {
  // By Bezout's identity, the integer combinations of nums are the multiples of their gcd.
  let divisor = 0;
  for (let value of nums) {
    while (value > 0) [divisor, value] = [value, divisor % value];
    if (divisor === 1) return true;
  }
  return false;
}
