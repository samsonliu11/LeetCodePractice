// Time: O(n)
// Space: O(n)
// Topic: Monotonic Queue, Prefix Sum
function shortestSubarray(nums: number[], k: number): number {
  const n = nums.length;
  const prefix = new Float64Array(n + 1);
  for (let i = 0; i < n; i++) prefix[i + 1] = prefix[i] + nums[i];
  // Possible starts with increasing prefix sums: a later start with a smaller sum is always better.
  const starts = new Int32Array(n + 1);
  let head = 0;
  let tail = 0;
  let best = n + 1;
  for (let end = 0; end <= n; end++) {
    // A start that has been matched would only give longer subarrays later.
    while (head < tail && prefix[end] - prefix[starts[head]] >= k) best = Math.min(best, end - starts[head++]);
    while (head < tail && prefix[starts[tail - 1]] >= prefix[end]) tail--;
    starts[tail++] = end;
  }
  return best > n ? -1 : best;
}
