// Time: O(n + V log V) for values below V = 2^16
// Space: O(V)
// Topic: Bit Manipulation, Inclusion-Exclusion
function countTriplets(nums: number[]): number {
  const bits = 16;
  // containing[mask] is the number of values that have all bits of mask.
  const containing = new Int32Array(1 << bits);
  for (const value of nums) containing[value]++;
  for (let bit = 1; bit < 1 << bits; bit <<= 1) {
    for (let mask = 0; mask < 1 << bits; mask++) if (!(mask & bit)) containing[mask] += containing[mask | bit];
  }

  // Inclusion-exclusion over the bits that all three values share.
  const sign = new Int8Array(1 << bits);
  sign[0] = 1;
  let total = 0;
  for (let mask = 0; mask < 1 << bits; mask++) {
    if (mask > 0) sign[mask] = -sign[mask & (mask - 1)];
    total += sign[mask] * containing[mask] ** 3;
  }
  return total;
}
