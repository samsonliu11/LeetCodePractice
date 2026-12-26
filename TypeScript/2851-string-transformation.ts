// Time: O(n + log k)
// Space: O(n)
// Topic: Math, Combinatorics, String Matching
function numberOfWays(s: string, t: string, k: number): number {
  const MOD = 1_000_000_007n;
  const power = (base: bigint, exponent: bigint): bigint => {
    let result = 1n;
    for (let factor = base % MOD; exponent > 0n; exponent >>= 1n) {
      if (exponent & 1n) result = (result * factor) % MOD;
      factor = (factor * factor) % MOD;
    }
    return result;
  };

  const n = s.length;
  const border = new Int32Array(n);
  for (let i = 1, length = 0; i < n; i++) {
    while (length > 0 && t.charCodeAt(i) !== t.charCodeAt(length)) length = border[length - 1];
    if (t.charCodeAt(i) === t.charCodeAt(length)) length++;
    border[i] = length;
  }
  // Counts the proper rotations of s that equal t by matching t inside s + s.
  let rotations = 0;
  for (let i = 1, length = 0; i < 2 * n - 1; i++) {
    const letter = s.charCodeAt(i < n ? i : i - n);
    while (length > 0 && (length === n || letter !== t.charCodeAt(length))) length = border[length - 1];
    if (letter === t.charCodeAt(length)) length++;
    if (length === n) rotations++;
  }

  // k nonzero shifts reach any fixed nonzero shift in ((n - 1)^k - (-1)^k) / n ways, and zero in (-1)^k more.
  const size = BigInt(n);
  const sign = k % 2 === 0 ? 1n : -1n;
  const each = ((power(size - 1n, BigInt(k)) - sign + MOD) * power(size, MOD - 2n)) % MOD;
  const ways = BigInt(rotations) * each + (s === t ? each + sign : 0n);
  return Number(((ways % MOD) + MOD) % MOD);
}
