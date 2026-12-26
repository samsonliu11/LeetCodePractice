// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Sorting
function minimumEffort(tasks: number[][]): number {
  // An exchange of neighbours shows that tasks leaving the most energy unused should come first.
  const order = [...tasks].sort((a, b) => b[1] - b[0] - (a[1] - a[0]));
  let spent = 0;
  let needed = 0;
  for (const [actual, minimum] of order) {
    needed = Math.max(needed, spent + minimum);
    spent += actual;
  }
  return needed;
}
