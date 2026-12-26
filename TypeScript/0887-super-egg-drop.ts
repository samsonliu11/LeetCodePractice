// Time: O(k log n)
// Space: O(k)
// Topic: Dynamic Programming, Math
function superEggDrop(k: number, n: number): number {
  // floors[eggs] is the tallest building that can be decided with the current number of moves.
  const floors = new Array<number>(k + 1).fill(0);
  let moves = 0;
  while (floors[k] < n) {
    moves++;
    // One drop decides its own floor plus a part below (broken) and a part above (intact).
    for (let eggs = k; eggs > 0; eggs--) floors[eggs] += floors[eggs - 1] + 1;
  }
  return moves;
}
