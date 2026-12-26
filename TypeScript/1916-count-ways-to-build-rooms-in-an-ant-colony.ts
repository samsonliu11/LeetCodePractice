// Time: O(n + log MOD)
// Space: O(n)
// Topic: Counting, Tree, Combinatorics
function waysToBuildRooms(prevRoom: number[]): number {
  const MOD = 1_000_000_007;
  // Splitting one factor keeps every intermediate product below 2^53.
  const multiply = (a: number, b: number): number =>
    (((a * (b >>> 16)) % MOD) * 65536 + a * (b & 65535)) % MOD;

  const n = prevRoom.length;
  const waiting = new Int32Array(n);
  for (let room = 1; room < n; room++) waiting[prevRoom[room]]++;
  const size = new Int32Array(n).fill(1);
  const ready: number[] = [];
  for (let room = 0; room < n; room++) if (waiting[room] === 0) ready.push(room);
  // The number of orders is n! divided by the product of all subtree sizes.
  let factorial = 1;
  let product = 1;
  for (let i = 0; i < n; i++) {
    const room = ready[i];
    factorial = multiply(factorial, i + 1);
    product = multiply(product, size[room]);
    if (room === 0) continue;
    size[prevRoom[room]] += size[room];
    if (--waiting[prevRoom[room]] === 0) ready.push(prevRoom[room]);
  }

  let result = factorial;
  for (let exponent = MOD - 2; exponent > 0; exponent = Math.floor(exponent / 2)) {
    if (exponent % 2 === 1) result = multiply(result, product);
    product = multiply(product, product);
  }
  return result;
}
