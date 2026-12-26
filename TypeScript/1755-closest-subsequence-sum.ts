// Time: O(2^(n / 2))
// Space: O(2^(n / 2))
// Topic: Meet in the Middle, Two Pointers
function minAbsDifference(nums: number[], goal: number): number {
  // All subset sums in ascending order, by merging the sums without and with each value.
  const subsetSums = (values: number[]): Int32Array => {
    let sums = new Int32Array(1);
    for (const value of values) {
      const merged = new Int32Array(2 * sums.length);
      let i = 0;
      let j = 0;
      for (let k = 0; k < merged.length; k++) {
        if (j === sums.length || (i < sums.length && sums[i] <= sums[j] + value)) merged[k] = sums[i++];
        else merged[k] = sums[j++] + value;
      }
      sums = merged;
    }
    return sums;
  };

  const half = nums.length >> 1;
  const first = subsetSums(nums.slice(0, half));
  const second = subsetSums(nums.slice(half));
  let closest = Infinity;
  for (let i = 0, j = second.length - 1; i < first.length && j >= 0; ) {
    const difference = first[i] + second[j] - goal;
    closest = Math.min(closest, Math.abs(difference));
    if (difference < 0) i++;
    else j--;
  }
  return closest;
}
