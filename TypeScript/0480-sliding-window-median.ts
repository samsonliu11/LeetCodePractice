// Time: O(n log n)
// Space: O(n)
// Topic: Sliding Window, Fenwick Tree
function medianSlidingWindow(nums: number[], k: number): number[] {
  const n = nums.length;
  // Distinct ranks from 1 to n make every element of the window identifiable.
  const order = Int32Array.from({ length: n }, (_, i) => i).sort((a, b) => nums[a] - nums[b]);
  const rank = new Int32Array(n);
  order.forEach((position, i) => (rank[position] = i + 1));

  const fenwick = new Int32Array(n + 1);
  const update = (at: number, change: number): void => {
    for (; at <= n; at += at & -at) fenwick[at] += change;
  };
  let top = 1;
  while (2 * top <= n) top *= 2;
  // The element of the window with exactly smaller elements before it.
  const select = (smaller: number): number => {
    let position = 0;
    for (let step = top; step > 0; step >>= 1) {
      if (position + step <= n && fenwick[position + step] <= smaller) {
        position += step;
        smaller -= fenwick[position];
      }
    }
    return nums[order[position]];
  };

  const medians: number[] = [];
  for (let i = 0; i < n; i++) {
    update(rank[i], 1);
    if (i >= k) update(rank[i - k], -1);
    if (i < k - 1) continue;
    const upper = select(k >> 1);
    medians.push(k % 2 === 1 ? upper : (upper + select((k >> 1) - 1)) / 2);
  }
  return medians;
}
