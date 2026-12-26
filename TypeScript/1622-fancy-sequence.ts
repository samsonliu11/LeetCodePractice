// Time: O(1) per operation
// Space: O(n)
// Topic: Math, Number Theory, Design
class Fancy {
  private static readonly MOD = 1_000_000_007;
  // inverse[m] is the modular inverse of m, from MOD = q * m + r and inverse[r].
  private static readonly inverse = Fancy.inverses(100);
  // A stored x currently stands for factor * x + shift.
  private readonly stored: number[] = [];
  private factor = 1;
  private factorInverse = 1;
  private shift = 0;

  append(val: number): void {
    this.stored.push(Fancy.multiply(val - this.shift + Fancy.MOD, this.factorInverse));
  }

  addAll(inc: number): void {
    this.shift = (this.shift + inc) % Fancy.MOD;
  }

  multAll(m: number): void {
    this.factor = (this.factor * m) % Fancy.MOD;
    this.shift = (this.shift * m) % Fancy.MOD;
    this.factorInverse = Fancy.multiply(this.factorInverse, Fancy.inverse[m]);
  }

  getIndex(idx: number): number {
    if (idx >= this.stored.length) return -1;
    return (Fancy.multiply(this.stored[idx], this.factor) + this.shift) % Fancy.MOD;
  }

  private static inverses(limit: number): number[] {
    const result = [0, 1];
    for (let m = 2; m <= limit; m++) {
      result.push(Fancy.multiply(Fancy.MOD - Math.floor(Fancy.MOD / m), result[Fancy.MOD % m]));
    }
    return result;
  }

  // Splitting b keeps every intermediate product below 2^53.
  private static multiply(a: number, b: number): number {
    return (((a * (b >>> 16)) % Fancy.MOD) * 65536 + a * (b & 65535)) % Fancy.MOD;
  }
}
