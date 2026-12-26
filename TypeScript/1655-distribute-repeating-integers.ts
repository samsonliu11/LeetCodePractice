// Time: O(n + m * 3^m)
// Space: O(2^m) plus the distinct values
// Topic: Dynamic Programming, Bitmask, Backtracking
function canDistribute(nums: number[], quantity: number[]): boolean {
  const counts = new Map<number, number>();
  for (const value of nums) counts.set(value, (counts.get(value) ?? 0) + 1);
  // At most one value per customer is needed, and the most frequent ones serve best.
  const stocks = [...counts.values()].sort((a, b) => b - a).slice(0, quantity.length);

  const size = 1 << quantity.length;
  const demand = new Array<number>(size).fill(0);
  for (let mask = 1; mask < size; mask++) {
    const rest = mask & (mask - 1);
    demand[mask] = demand[rest] + quantity[31 - Math.clz32(mask ^ rest)];
  }
  const served = new Array<boolean>(size).fill(false);
  served[0] = true;
  for (const stock of stocks) {
    for (let mask = size - 1; mask > 0; mask--) {
      for (let group = mask; group > 0 && !served[mask]; group = (group - 1) & mask) {
        served[mask] = demand[group] <= stock && served[mask ^ group];
      }
    }
  }
  return served[size - 1];
}
