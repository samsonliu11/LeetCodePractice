// Time: O(n log k + d^2) for d divisors of k
// Space: O(d)
// Topic: Math, Number Theory, Hash Table
function countPairs(nums: number[], k: number): number {
  // Only the common divisor with k matters, and k has at most 128 divisors.
  const counts = new Map<number, number>();
  for (const value of nums) {
    let [a, b] = [value, k];
    while (b > 0) [a, b] = [b, a % b];
    counts.set(a, (counts.get(a) ?? 0) + 1);
  }
  let pairs = 0;
  for (const [a, countA] of counts) {
    for (const [b, countB] of counts) {
      if ((a * b) % k !== 0) continue;
      if (a < b) pairs += countA * countB;
      else if (a === b) pairs += (countA * (countA - 1)) / 2;
    }
  }
  return pairs;
}
