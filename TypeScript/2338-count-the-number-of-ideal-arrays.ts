// Time: O(V log log V + V log V + n) for values up to V
// Space: O(n + V)
// Topic: Math, Combinatorics, Number Theory
function idealArrays(n: number, maxValue: number): number {
  const MOD = 1_000_000_007;
  // Splitting b keeps every intermediate product below 2^53.
  const multiply = (a: number, b: number): number => (((a * (b >>> 16)) % MOD) * 65536 + a * (b & 65535)) % MOD;

  // choose[e] = C(n - 1 + e, e): ways to spread e copies of a prime over the n steps to the last
  // value. No value up to 10^4 has more than 13 prime factors.
  const inverse = [0, 1];
  for (let i = 2; i <= 13; i++) inverse.push(multiply(MOD - Math.floor(MOD / i), inverse[MOD % i]));
  const choose = [1];
  for (let e = 1; e <= 13; e++) choose.push(multiply(multiply(choose[e - 1], n - 1 + e), inverse[e]));

  // ways[v] counts the arrays that end in v; primes contribute independent factors.
  const ways = new Array<number>(maxValue + 1).fill(1);
  const composite = new Uint8Array(maxValue + 1);
  let total = 0;
  for (let value = 1; value <= maxValue; value++) {
    if (value > 1 && !composite[value]) {
      for (let multiple = value; multiple <= maxValue; multiple += value) {
        composite[multiple] = 1;
        let copies = 0;
        for (let rest = multiple; rest % value === 0; rest /= value) copies++;
        ways[multiple] = multiply(ways[multiple], choose[copies]);
      }
    }
    total = (total + ways[value]) % MOD;
  }
  return total;
}
