// Time: O(n * k)
// Space: O(k)
// Topic: Dynamic Programming, Prefix Sum
function maximumStrength(nums: number[], k: number): number {
  // Intermediate values reach 1.25 * 10^18 beyond the exact range of numbers, so every value is
  // kept as high * 2^40 + low with 0 <= low < 2^40.
  const BASE = 2 ** 40;
  // open[i]: subarray i ends at the current element; closed[i]: exactly i subarrays so far.
  const openHigh = new Float64Array(k + 1).fill(-Infinity);
  const openLow = new Float64Array(k + 1);
  const closedHigh = new Float64Array(k + 1).fill(-Infinity);
  const closedLow = new Float64Array(k + 1);
  closedHigh[0] = 0;
  nums.forEach((value, seen) => {
    for (let i = Math.min(k, seen + 1); i > 0; i--) {
      // Extend the open subarray or start it after the first i - 1 are complete.
      let high = openHigh[i];
      let low = openLow[i];
      if (closedHigh[i - 1] > high || (closedHigh[i - 1] === high && closedLow[i - 1] > low)) {
        high = closedHigh[i - 1];
        low = closedLow[i - 1];
      }
      low += (i % 2 ? 1 : -1) * (k - i + 1) * value;
      const carry = Math.floor(low / BASE);
      high += carry;
      low -= carry * BASE;
      openHigh[i] = high;
      openLow[i] = low;
      if (high > closedHigh[i] || (high === closedHigh[i] && low > closedLow[i])) {
        closedHigh[i] = high;
        closedLow[i] = low;
      }
    }
  });
  return Number(BigInt(closedHigh[k]) * BigInt(BASE) + BigInt(closedLow[k]));
}
