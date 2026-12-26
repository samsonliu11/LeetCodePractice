// Time: O(n * 2^n + m log(k * c)) for m distinct common multiples and coins up to c
// Space: O(2^n)
// Topic: Binary Search, Inclusion-Exclusion, Number Theory
function findKthSmallest(coins: number[], k: number): number {
  const gcd = (a: number, b: number): number => (b === 0 ? a : gcd(b, a % b));
  // Signed inclusion-exclusion weight of every least common multiple of selected coins. These are
  // at most lcm(1..25) < 2^35.
  const weights = new Map<number, number>();
  for (const coin of coins) {
    // Multiples of a smaller coin add no amounts.
    if (coins.some((other) => other < coin && coin % other === 0)) continue;
    for (const [multiple, weight] of [...weights]) {
      const common = (multiple / gcd(multiple, coin)) * coin;
      weights.set(common, (weights.get(common) ?? 0) - weight);
    }
    weights.set(coin, (weights.get(coin) ?? 0) + 1);
  }

  let low = 1;
  let high = k * Math.min(...coins);
  while (low < high) {
    const middle = Math.floor((low + high) / 2);
    let amounts = 0;
    for (const [multiple, weight] of weights) amounts += weight * Math.floor(middle / multiple);
    if (amounts >= k) high = middle;
    else low = middle + 1;
  }
  return low;
}
