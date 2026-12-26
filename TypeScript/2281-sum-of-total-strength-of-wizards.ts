// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack, Prefix Sum
function totalStrength(strength: number[]): number {
  const MOD = 1_000_000_007;
  // Splitting b keeps every intermediate product below 2^53.
  const multiply = (a: number, b: number): number => (((a * (b >>> 16)) % MOD) * 65536 + a * (b & 65535)) % MOD;
  const n = strength.length;
  // sums[i] adds up the prefix sums of all lengths below i.
  const sums = [0];
  for (let i = 0, prefix = 0; i <= n; i++) {
    sums.push((sums[i] + prefix) % MOD);
    prefix = (prefix + strength[i]) % MOD;
  }

  let total = 0;
  const stack: number[] = [];
  for (let end = 0; end <= n; end++) {
    // The popped wizard is the last weakest one of all groups within start < l <= i <= r < end.
    while (stack.length > 0 && (end === n || strength[stack[stack.length - 1]] >= strength[end])) {
      const i = stack.pop() ?? 0;
      const start = stack.length > 0 ? stack[stack.length - 1] : -1;
      const upper = multiply((sums[end + 1] - sums[i + 1] + MOD) % MOD, i - start);
      const lower = multiply((sums[i + 1] - sums[start + 1] + MOD) % MOD, end - i);
      total = (total + multiply((upper - lower + MOD) % MOD, strength[i])) % MOD;
    }
    stack.push(end);
  }
  return total;
}
