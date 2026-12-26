// Time: O(n^2)
// Space: O(n)
// Topic: Math, Combinatorics
function getPermutation(n: number, k: number): string {
  const unused = Array.from({ length: n }, (_, i) => i + 1);
  let block = unused.reduce((product, digit) => product * digit, 1);
  let index = k - 1;
  let result = "";
  for (let left = n; left > 0; left--) {
    // Every choice of the next digit starts a block of (left - 1)! permutations.
    block /= left;
    result += unused.splice(Math.floor(index / block), 1)[0];
    index %= block;
  }
  return result;
}
