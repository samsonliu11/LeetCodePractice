// Time: O(n log S) for the total S
// Space: O(1)
// Topic: Binary Search, Greedy
function splitArray(nums: number[], k: number): number {
  const fits = (limit: number): boolean => {
    let parts = 1;
    let sum = 0;
    for (const value of nums) {
      sum += value;
      if (sum > limit) {
        parts++;
        sum = value;
      }
    }
    return parts <= k;
  };

  let low = Math.max(...nums);
  let high = nums.reduce((a, b) => a + b, 0);
  while (low < high) {
    const middle = Math.floor((low + high) / 2);
    if (fits(middle)) high = middle;
    else low = middle + 1;
  }
  return low;
}
