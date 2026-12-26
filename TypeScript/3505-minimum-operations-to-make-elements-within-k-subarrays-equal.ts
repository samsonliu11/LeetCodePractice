// Time: O(n log n + n * k)
// Space: O(n)
// Topic: Dynamic Programming, Sliding Window, Fenwick Tree
function minOperations(nums: number[], x: number, k: number): number {
  const n = nums.length;
  // Distinct ranks from 1 to n; the Fenwick trees hold the window's elements and values by rank.
  const order = Int32Array.from({ length: n }, (_, i) => i).sort((a, b) => nums[a] - nums[b]);
  const rank = new Int32Array(n);
  order.forEach((position, i) => (rank[position] = i + 1));
  const counts = new Int32Array(n + 1);
  const sums = new Float64Array(n + 1);
  const update = (i: number, change: number): void => {
    for (let at = rank[i]; at <= n; at += at & -at) {
      counts[at] += change;
      sums[at] += change * nums[i];
    }
  };
  let top = 1;
  while (2 * top <= n) top *= 2;

  // cost[i] makes the window from i on equal to its median.
  const cost = new Float64Array(n - x + 1);
  const half = x >> 1;
  let total = 0;
  for (let end = 0; end < n; end++) {
    update(end, 1);
    total += nums[end];
    if (end >= x) {
      update(end - x, -1);
      total -= nums[end - x];
    }
    if (end < x - 1) continue;
    // Skip the lower half of the window; the next element is a median.
    let position = 0;
    let lower = 0;
    for (let step = top, left = half; step > 0; step >>= 1) {
      if (position + step > n || counts[position + step] > left) continue;
      position += step;
      left -= counts[position];
      lower += sums[position];
    }
    cost[end - x + 1] = total - 2 * lower - (x - 2 * half) * nums[order[position]];
  }

  // best[i] is the least cost for the current number of subarrays within the first i elements.
  let best = new Float64Array(n + 1);
  for (let count = 1; count <= k; count++) {
    const next = new Float64Array(n + 1).fill(Infinity);
    for (let end = count * x; end <= n; end++) next[end] = Math.min(next[end - 1], best[end - x] + cost[end - x]);
    best = next;
  }
  return best[n];
}
