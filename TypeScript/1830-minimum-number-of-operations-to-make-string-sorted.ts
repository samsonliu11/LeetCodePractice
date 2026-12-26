// Time: O(A * n) for an alphabet of A letters
// Space: O(n + A)
// Topic: Math, Combinatorics, String
function makeStringSorted(s: string): number {
  const MOD = 1_000_000_007;
  // Splitting b keeps every intermediate product below 2^53.
  const multiply = (a: number, b: number): number => (((a * (b >>> 16)) % MOD) * 65536 + a * (b & 65535)) % MOD;
  const inverse = [0, 1];
  for (let i = 2; i <= s.length; i++) inverse.push(multiply(MOD - Math.floor(MOD / i), inverse[MOD % i]));

  // Each operation goes to the previous permutation, so the answer is the rank of s.
  const counts = new Array<number>(26).fill(0);
  let arrangements = 1;
  let rank = 0;
  for (let i = s.length - 1; i >= 0; i--) {
    const letter = s.charCodeAt(i) - 97;
    const length = s.length - i;
    counts[letter]++;
    // Arrangements of the suffix from i on: length! / product of counts!.
    arrangements = multiply(multiply(arrangements, length), inverse[counts[letter]]);
    // Of these, a share of smaller / length starts with a smaller letter than s[i].
    let smaller = 0;
    for (let other = 0; other < letter; other++) smaller += counts[other];
    rank = (rank + multiply(multiply(arrangements, inverse[length]), smaller)) % MOD;
  }
  return rank;
}
