// Time: O(n * k)
// Space: O(k)
// Topic: Dynamic Programming, Combinatorics
function rearrangeSticks(n: number, k: number): number {
  // ways[visible] for the current number of sticks: insert them from the longest to the shortest.
  const ways = new Array<number>(k + 1).fill(0);
  ways[0] = 1;
  for (let sticks = 1; sticks <= n; sticks++) {
    // The new shortest stick is visible only in front and otherwise follows any of the others.
    for (let visible = k; visible > 0; visible--) {
      ways[visible] = (ways[visible - 1] + ways[visible] * (sticks - 1)) % 1_000_000_007;
    }
    ways[0] = 0;
  }
  return ways[k];
}
