// Time: O(n^2 * 4^n + n^2 log V) for values up to V
// Space: O(4^n)
// Topic: Dynamic Programming, Bitmask, Number Theory
function maxScore(nums: number[]): number {
  const pairs: { mask: number; divisor: number }[] = [];
  nums.forEach((value, i) => {
    for (let j = 0; j < i; j++) {
      let [a, b] = [value, nums[j]];
      while (b > 0) [a, b] = [b, a % b];
      pairs.push({ mask: (1 << i) | (1 << j), divisor: a });
    }
  });

  const size = 1 << nums.length;
  const best = new Int32Array(size);
  const operations = new Uint8Array(size);
  for (let used = 0; used < size; used++) {
    // States with an odd or unreachable selection have no operations recorded.
    if (used > 0 && operations[used] === 0) continue;
    for (const { mask, divisor } of pairs) {
      if (used & mask) continue;
      const after = used | mask;
      operations[after] = operations[used] + 1;
      best[after] = Math.max(best[after], best[used] + operations[after] * divisor);
    }
  }
  return best[size - 1];
}
