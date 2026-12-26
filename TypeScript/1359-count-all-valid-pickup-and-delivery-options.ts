// Time: O(n)
// Space: O(1)
// Topic: Math, Combinatorics
function countOrders(n: number): number {
  const MOD = 1_000_000_007;
  let count = 1;
  // The last delivery is one of the i orders; its pickup has 2i - 1 places before it.
  for (let i = 1; i <= n; i++) count = (count * i * (2 * i - 1)) % MOD;
  return count;
}
