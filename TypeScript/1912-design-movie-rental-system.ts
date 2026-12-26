// Time: O(log E) amortized per operation
// Space: O(E)
// Topic: Hash Table, Heap, Design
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

class MovieRentingSystem {
  private static readonly MOVIES = 10_001;
  private readonly shops: number;
  private readonly prices = new Map<number, number>();
  private readonly rented = new Set<number>();
  // Heap entries are numbers whose order is the required one; outdated entries are dropped on sight.
  private readonly available = new Map<number, NumberHeap>();
  private readonly out = new NumberHeap();

  constructor(n: number, entries: number[][]) {
    this.shops = n;
    for (const [shop, movie, price] of entries) {
      this.prices.set(this.copy(shop, movie), price);
      if (!this.available.has(movie)) this.available.set(movie, new NumberHeap());
      this.available.get(movie)?.push(price * n + shop);
    }
  }

  search(movie: number): number[] {
    const heap = this.available.get(movie);
    if (!heap) return [];
    const entries = this.cheapest(heap, (entry) => !this.rented.has(this.copy(entry % this.shops, movie)));
    return entries.map((entry) => entry % this.shops);
  }

  rent(shop: number, movie: number): void {
    const copy = this.copy(shop, movie);
    this.rented.add(copy);
    // Price, shop and movie packed together stay below 4 * 10^13.
    this.out.push(this.price(copy) * this.shops * MovieRentingSystem.MOVIES + copy);
  }

  drop(shop: number, movie: number): void {
    const copy = this.copy(shop, movie);
    this.rented.delete(copy);
    this.available.get(movie)?.push(this.price(copy) * this.shops + shop);
  }

  report(): number[][] {
    const copies = this.shops * MovieRentingSystem.MOVIES;
    return this.cheapest(this.out, (entry) => this.rented.has(entry % copies)).map((entry) => {
      const copy = entry % copies;
      const movie = copy % MovieRentingSystem.MOVIES;
      return [(copy - movie) / MovieRentingSystem.MOVIES, movie];
    });
  }

  private copy(shop: number, movie: number): number {
    return shop * MovieRentingSystem.MOVIES + movie;
  }

  private price(copy: number): number {
    return this.prices.get(copy) ?? 0;
  }

  private cheapest(heap: NumberHeap, current: (entry: number) => boolean): number[] {
    const found: number[] = [];
    while (heap.size > 0 && found.length < 5) {
      const entry = heap.pop();
      // A copy that changed hands repeatedly has equal entries, which leave the heap in a row.
      if (entry !== found[found.length - 1] && current(entry)) found.push(entry);
    }
    for (const entry of found) heap.push(entry);
    return found;
  }
}
