// Time: O(log C) per booking for coordinates up to C
// Space: O(n log C)
// Topic: Intervals, Segment Tree, Design
class MyCalendarThree {
  // Sparse segment tree: whole[v] counts bookings covering v entirely, most[v] the busiest moment in v.
  private readonly whole = new Map<number, number>();
  private readonly most = new Map<number, number>();

  book(startTime: number, endTime: number): number {
    this.add(1, 0, 2 ** 30, startTime, endTime);
    return this.busiest(1);
  }

  private busiest(node: number): number {
    return this.most.get(node) ?? 0;
  }

  private add(node: number, from: number, to: number, start: number, end: number): void {
    if (end <= from || to <= start) return;
    if (start <= from && to <= end) {
      this.whole.set(node, (this.whole.get(node) ?? 0) + 1);
      this.most.set(node, this.busiest(node) + 1);
      return;
    }
    const middle = (from + to) / 2;
    this.add(2 * node, from, middle, start, end);
    this.add(2 * node + 1, middle, to, start, end);
    this.most.set(node, (this.whole.get(node) ?? 0) + Math.max(this.busiest(2 * node), this.busiest(2 * node + 1)));
  }
}
