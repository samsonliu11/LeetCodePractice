// Time: O(n + V log V + q log V) for values up to V
// Space: O(V)
// Topic: Number Theory, Inclusion-Exclusion, Prefix Sum, Binary Search
function gcdValues(nums: number[], queries: number[]): number[] {
  const limit = nums.reduce((a, b) => Math.max(a, b));
  const counts = new Int32Array(limit + 1);
  for (const value of nums) counts[value]++;
  // pairs[g]: pairs of multiples of g without those counted for a larger common divisor.
  const pairs = new Float64Array(limit + 1);
  for (let divisor = limit; divisor > 0; divisor--) {
    let multiples = 0;
    let larger = 0;
    for (let multiple = divisor; multiple <= limit; multiple += divisor) {
      multiples += counts[multiple];
      larger += pairs[multiple];
    }
    pairs[divisor] = (multiples * (multiples - 1)) / 2 - larger;
  }
  for (let divisor = 1; divisor <= limit; divisor++) pairs[divisor] += pairs[divisor - 1];

  return queries.map((index) => {
    let low = 1;
    let high = limit;
    while (low < high) {
      const middle = (low + high) >> 1;
      if (pairs[middle] > index) high = middle;
      else low = middle + 1;
    }
    return low;
  });
}
