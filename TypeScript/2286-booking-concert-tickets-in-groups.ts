// Time: O((n + q) log n)
// Space: O(n)
// Topic: Greedy, Fenwick Tree, Design, Segment Tree
class BookMyShow {
  private readonly n: number;
  private readonly m: number;
  private readonly size: number;
  // most is a max tree of the free seats per row; total is a Fenwick tree of the same values.
  private readonly most: Int32Array;
  private readonly total: Float64Array;
  // All rows before firstOpen are full.
  private firstOpen = 0;

  constructor(n: number, m: number) {
    this.n = n;
    this.m = m;
    let size = 1;
    while (size < n) size *= 2;
    this.size = size;
    this.most = new Int32Array(2 * size);
    this.most.fill(m, size, size + n);
    for (let node = size - 1; node > 0; node--) this.most[node] = Math.max(this.most[2 * node], this.most[2 * node + 1]);
    this.total = Float64Array.from({ length: n + 1 }, (_, i) => (i & -i) * m);
  }

  gather(k: number, maxRow: number): number[] {
    if (this.most[1] < k) return [];
    let node = 1;
    while (node < this.size) node = this.most[2 * node] >= k ? 2 * node : 2 * node + 1;
    const row = node - this.size;
    if (row > maxRow) return [];
    const seat = this.m - this.most[node];
    this.take(row, k);
    return [row, seat];
  }

  scatter(k: number, maxRow: number): boolean {
    let free = 0;
    for (let i = maxRow + 1; i > 0; i -= i & -i) free += this.total[i];
    if (free < k) return false;
    // Every iteration but the last fills a row for good.
    while (k > 0) {
      const seats = Math.min(k, this.most[this.size + this.firstOpen]);
      if (seats > 0) this.take(this.firstOpen, seats);
      k -= seats;
      if (this.most[this.size + this.firstOpen] === 0) this.firstOpen++;
    }
    return true;
  }

  private take(row: number, seats: number): void {
    for (let i = row + 1; i <= this.n; i += i & -i) this.total[i] -= seats;
    let node = this.size + row;
    this.most[node] -= seats;
    for (node >>= 1; node > 0; node >>= 1) this.most[node] = Math.max(this.most[2 * node], this.most[2 * node + 1]);
  }
}
