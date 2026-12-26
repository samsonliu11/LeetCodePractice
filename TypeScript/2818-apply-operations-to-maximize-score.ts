// Time: O(V log log V + n log n + n log k) for values up to V
// Space: O(V + n)
// Topic: Monotonic Stack, Greedy, Number Theory
function maximumScore(nums: number[], k: number): number {
  const MOD = 1_000_000_007;
  // Splitting b keeps every intermediate product below 2^53.
  const multiply = (a: number, b: number): number => (((a * (b >>> 16)) % MOD) * 65536 + a * (b & 65535)) % MOD;
  const limit = nums.reduce((a, b) => Math.max(a, b));
  const primeScore = new Uint8Array(limit + 1);
  for (let prime = 2; prime <= limit; prime++) {
    if (primeScore[prime] > 0) continue;
    for (let multiple = prime; multiple <= limit; multiple += prime) primeScore[multiple]++;
  }

  // chosen[i] counts subarrays whose first element of the highest score is at i.
  const n = nums.length;
  const chosen = new Array<number>(n).fill(0);
  const stack: number[] = [];
  for (let i = 0; i <= n; i++) {
    for (let top = stack.length - 1; top >= 0; top--) {
      if (i < n && primeScore[nums[stack[top]]] >= primeScore[nums[i]]) break;
      const start = top > 0 ? stack[top - 1] : -1;
      chosen[stack[top]] = (stack[top] - start) * (i - stack[top]);
      stack.pop();
    }
    stack.push(i);
  }

  let score = 1;
  for (const i of nums.map((_, i) => i).sort((a, b) => nums[b] - nums[a])) {
    const times = Math.min(k, chosen[i]);
    k -= times;
    for (let power = nums[i], exponent = times; exponent > 0; exponent = Math.floor(exponent / 2)) {
      if (exponent % 2 === 1) score = multiply(score, power);
      power = multiply(power, power);
    }
    if (k === 0) break;
  }
  return score;
}
