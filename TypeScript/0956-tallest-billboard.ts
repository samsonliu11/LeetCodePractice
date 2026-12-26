// Time: O(n * S) for the total length S
// Space: O(S)
// Topic: Dynamic Programming, Knapsack
function tallestBillboard(rods: number[]): number {
  const total = rods.reduce((a, b) => a + b, 0);
  // shorter[d] is the greatest height of the shorter support when the supports differ by d.
  let shorter = new Int32Array(total + 1).fill(-1);
  shorter[0] = 0;
  let reach = 0;
  for (const rod of rods) {
    const next = shorter.slice();
    for (let difference = 0; difference <= reach; difference++) {
      const height = shorter[difference];
      if (height < 0) continue;
      const wider = difference + rod;
      const narrower = Math.abs(difference - rod);
      next[wider] = Math.max(next[wider], height);
      next[narrower] = Math.max(next[narrower], height + Math.min(difference, rod));
    }
    reach += rod;
    shorter = next;
  }
  return shorter[0];
}
