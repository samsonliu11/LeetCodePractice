// Time: O(2^n)
// Space: O(2^n)
// Topic: Meet in the Middle, Two Pointers
function minimumDifference(nums: number[]): number {
  const n = nums.length / 2;
  // Merges the sorted sums without a value and the sorted sums that it is added to.
  const merge = (without: Int32Array, joined: Int32Array, value: number): Int32Array => {
    const merged = new Int32Array(without.length + joined.length);
    for (let i = 0, j = 0, k = 0; k < merged.length; k++) {
      if (j === joined.length || (i < without.length && without[i] <= joined[j] + value)) merged[k] = without[i++];
      else merged[k] = joined[j++] + value;
    }
    return merged;
  };
  // Sorted subset sums of a half by the number of elements.
  const sumsBySize = (values: number[]): Int32Array[] => {
    const none = new Int32Array(0);
    let groups: Int32Array[] = [new Int32Array(1), ...values.map(() => none)];
    for (const value of values) groups = groups.map((group, size) => merge(group, size > 0 ? groups[size - 1] : none, value));
    return groups;
  };

  const total = nums.reduce((a, b) => a + b, 0);
  const left = sumsBySize(nums.slice(0, n));
  const right = sumsBySize(nums.slice(n));
  let closest = Infinity;
  for (let size = 0; size <= n; size++) {
    const [first, second] = [left[size], right[n - size]];
    for (let i = 0, j = second.length - 1; i < first.length && j >= 0; ) {
      const difference = 2 * (first[i] + second[j]) - total;
      closest = Math.min(closest, Math.abs(difference));
      if (difference < 0) i++;
      else j--;
    }
  }
  return closest;
}
