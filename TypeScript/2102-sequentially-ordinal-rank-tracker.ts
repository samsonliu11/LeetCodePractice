// Time: O(log n) per operation
// Space: O(n)
// Topic: Heap, Design
class OrderedHeap<T> {
  private readonly items: T[] = [];

  constructor(private readonly before: (a: T, b: T) => boolean) {}

  push(item: T): void {
    const items = this.items;
    let i = items.length;
    items.push(item);
    while (i > 0) {
      const parent = (i - 1) >> 1;
      if (!this.before(item, items[parent])) break;
      items[i] = items[parent];
      i = parent;
    }
    items[i] = item;
  }

  pop(): T | undefined {
    const items = this.items;
    const top = items[0];
    const item = items.pop();
    if (item === undefined || items.length === 0) return top;
    let i = 0;
    for (let child = 1; child < items.length; child = 2 * i + 1) {
      if (child + 1 < items.length && this.before(items[child + 1], items[child])) child++;
      if (!this.before(items[child], item)) break;
      items[i] = items[child];
      i = child;
    }
    items[i] = item;
    return top;
  }
}

interface Place {
  name: string;
  score: number;
}

class SORTracker {
  private static better(a: Place, b: Place): boolean {
    return a.score > b.score || (a.score === b.score && a.name < b.name);
  }

  // The best places, as many as there were queries, with the worst of them on top.
  private readonly best = new OrderedHeap<Place>((a, b) => SORTracker.better(b, a));
  private readonly rest = new OrderedHeap<Place>(SORTracker.better);

  add(name: string, score: number): void {
    this.best.push({ name, score });
    const demoted = this.best.pop();
    if (demoted) this.rest.push(demoted);
  }

  get(): string {
    const place = this.rest.pop();
    if (!place) return "";
    this.best.push(place);
    return place.name;
  }
}
