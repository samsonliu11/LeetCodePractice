// Time: O(m log m + n * min(n, m) * log m)
// Space: O(n + m)
// Topic: Dynamic Programming, Binary Search
function makeArrayIncreasing(arr1: number[], arr2: number[]): number {
  const choices = [...new Set(arr2)].sort((a, b) => a - b);
  const above = (value: number): number => {
    let low = 0;
    let high = choices.length;
    while (low < high) {
      const middle = (low + high) >> 1;
      if (choices[middle] <= value) low = middle + 1;
      else high = middle;
    }
    return low < choices.length ? choices[low] : Infinity;
  };

  // last[c] is the smallest possible last value after exactly c replacements.
  let last = [-Infinity];
  for (const value of arr1) {
    const next = new Array<number>(last.length + 1).fill(Infinity);
    last.forEach((previous, count) => {
      if (value > previous) next[count] = Math.min(next[count], value);
      next[count + 1] = above(previous);
    });
    // More replacements than distinct choices are never possible.
    last = next.slice(0, choices.length + 1);
  }
  return last.findIndex((value) => value < Infinity);
}
