// Time: O(log V) per operation for values up to V
// Space: O(m + V)
// Topic: Sliding Window, Fenwick Tree, Design
class MKAverage {
  private static readonly SIZE = 1 << 17;
  private readonly window: Int32Array;
  private seen = 0;
  // Fenwick trees over values: how many window elements there are and what they add up to.
  private readonly counts = new Int32Array(MKAverage.SIZE + 1);
  private readonly sums = new Float64Array(MKAverage.SIZE + 1);

  constructor(private readonly m: number, private readonly k: number) {
    this.window = new Int32Array(m);
  }

  addElement(num: number): void {
    const slot = this.seen++ % this.m;
    if (this.seen > this.m) this.update(this.window[slot], -1);
    this.window[slot] = num;
    this.update(num, 1);
  }

  calculateMKAverage(): number {
    if (this.seen < this.m) return -1;
    const { m, k } = this;
    return Math.floor((this.smallest(m - k) - this.smallest(k)) / (m - 2 * k));
  }

  private update(value: number, change: number): void {
    for (let i = value; i <= MKAverage.SIZE; i += i & -i) {
      this.counts[i] += change;
      this.sums[i] += change * value;
    }
  }

  // Sum of the smallest elements of the window.
  private smallest(amount: number): number {
    let position = 0;
    let total = 0;
    for (let step = MKAverage.SIZE; step > 0; step >>= 1) {
      const next = position + step;
      if (next <= MKAverage.SIZE && this.counts[next] < amount) {
        position = next;
        amount -= this.counts[next];
        total += this.sums[next];
      }
    }
    // The elements still missing all equal the next value.
    return total + amount * (position + 1);
  }
}
