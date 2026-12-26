// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Heap, Sorting
class NumberHeap {
  private readonly items: number[] = [];

  get size(): number {
    return this.items.length;
  }

  push(value: number): void {
    const items = this.items;
    let i = items.length;
    items.push(value);
    while (i > 0) {
      const parent = (i - 1) >> 1;
      if (items[parent] <= value) break;
      items[i] = items[parent];
      i = parent;
    }
    items[i] = value;
  }

  pop(): number {
    const items = this.items;
    const top = items[0];
    const value = items.pop() ?? 0;
    if (items.length === 0) return top;
    let i = 0;
    for (let child = 1; child < items.length; child = 2 * i + 1) {
      if (child + 1 < items.length && items[child + 1] < items[child]) child++;
      if (items[child] >= value) break;
      items[i] = items[child];
      i = child;
    }
    items[i] = value;
    return top;
  }
}

function scheduleCourse(courses: number[][]): number {
  const taken = new NumberHeap();
  let days = 0;
  for (const [duration, lastDay] of [...courses].sort((a, b) => a[1] - b[1])) {
    days += duration;
    taken.push(-duration);
    // Dropping the longest course keeps the number of courses and leaves the most time.
    if (days > lastDay) days += taken.pop();
  }
  return taken.size;
}
