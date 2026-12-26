// Time: O(n + m)
// Space: O(m)
// Topic: Arrays, String Matching
function countMatchingSubarrays(nums: number[], pattern: number[]): number {
  const m = pattern.length;
  const border = new Int32Array(m);
  for (let i = 1, length = 0; i < m; i++) {
    while (length > 0 && pattern[i] !== pattern[length]) length = border[length - 1];
    if (pattern[i] === pattern[length]) length++;
    border[i] = length;
  }
  let matches = 0;
  for (let i = 1, length = 0; i < nums.length; i++) {
    const trend = nums[i] > nums[i - 1] ? 1 : nums[i] < nums[i - 1] ? -1 : 0;
    while (length > 0 && trend !== pattern[length]) length = border[length - 1];
    if (trend === pattern[length]) length++;
    if (length === m) {
      matches++;
      length = border[m - 1];
    }
  }
  return matches;
}
