// Time: O(n * sqrt(V) / log V) for values up to V
// Space: O(P) for the distinct prime factors
// Topic: Math, Number Theory, Intervals
function findValidSplit(nums: number[]): number {
  const primes: number[] = [];
  for (let value = 2; value <= 1000; value++) if (primes.every((prime) => value % prime !== 0)) primes.push(value);

  const factors = nums.map((value) => {
    const found: number[] = [];
    for (const prime of primes) {
      if (prime * prime > value) break;
      if (value % prime !== 0) continue;
      found.push(prime);
      while (value % prime === 0) value /= prime;
    }
    if (value > 1) found.push(value);
    return found;
  });
  const last = new Map<number, number>();
  factors.forEach((found, i) => found.forEach((prime) => last.set(prime, i)));

  // A split must lie behind the last occurrence of every prime seen before it.
  let end = 0;
  for (let i = 0; i <= end; i++) for (const prime of factors[i]) end = Math.max(end, last.get(prime) ?? 0);
  return end < nums.length - 1 ? end : -1;
}
