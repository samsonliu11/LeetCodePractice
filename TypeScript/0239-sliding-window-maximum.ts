// Time: O(n)
// Space: O(n)
// Topic: Monotonic Queue, Sliding Window
function maxSlidingWindow(nums: number[], k: number): number[] {
  // Positions in the window whose values are not exceeded later, so the first has the maximum.
  const queue = new Int32Array(nums.length);
  let head = 0;
  let tail = 0;
  const result: number[] = [];
  for (let i = 0; i < nums.length; i++) {
    if (head < tail && queue[head] <= i - k) head++;
    while (head < tail && nums[queue[tail - 1]] <= nums[i]) tail--;
    queue[tail++] = i;
    if (i >= k - 1) result.push(nums[queue[head]]);
  }
  return result;
}
