// Time: O(n)
// Space: O(1)
// Topic: Greedy, Array
function findMinMoves(machines: number[]): number {
  const average = machines.reduce((a, b) => a + b, 0) / machines.length;
  if (!Number.isInteger(average)) return -1;
  let moves = 0;
  let surplus = 0;
  for (const dresses of machines) {
    surplus += dresses - average;
    // One dress per move crosses each border, and one dress per move leaves each machine.
    moves = Math.max(moves, Math.abs(surplus), dresses - average);
  }
  return moves;
}
