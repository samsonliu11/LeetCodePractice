// Time: O(1) expected per insertion, O(k log k) to list k intervals
// Space: O(n)
// Topic: Hash Table, Intervals, Design
class SummaryRanges {
  private readonly seen = new Set<number>();
  // Every interval is known by both of its ends.
  private readonly endOf = new Map<number, number>();
  private readonly startOf = new Map<number, number>();

  addNum(value: number): void {
    if (this.seen.has(value)) return;
    this.seen.add(value);
    const start = this.startOf.get(value - 1) ?? value;
    const end = this.endOf.get(value + 1) ?? value;
    this.startOf.delete(value - 1);
    this.endOf.delete(value + 1);
    this.endOf.set(start, end);
    this.startOf.set(end, start);
  }

  getIntervals(): number[][] {
    return [...this.endOf].sort((a, b) => a[0] - b[0]);
  }
}
