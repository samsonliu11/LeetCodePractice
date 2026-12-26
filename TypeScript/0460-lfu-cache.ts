// Time: O(1) expected per operation
// Space: O(capacity + g) for g different use counts so far
// Topic: Hash Table, Linked List, Design
class CacheEntry {
  // Entries form circular lists; a list is represented by an extra head entry.
  previous: CacheEntry = this;
  next: CacheEntry = this;
  uses = 1;

  constructor(readonly key: number, public value: number) {}

  unlink(): void {
    this.previous.next = this.next;
    this.next.previous = this.previous;
  }

  insertBefore(other: CacheEntry): void {
    this.previous = other.previous;
    this.next = other;
    other.previous.next = this;
    other.previous = this;
  }
}

class LFUCache {
  private readonly entries = new Map<number, CacheEntry>();
  // One list per use count, from the least to the most recently used entry.
  private readonly lists: CacheEntry[] = [];
  private fewest = 1;

  constructor(private readonly capacity: number) {}

  get(key: number): number {
    const entry = this.entries.get(key);
    if (!entry) return -1;
    this.touch(entry);
    return entry.value;
  }

  put(key: number, value: number): void {
    let entry = this.entries.get(key);
    if (entry) {
      entry.value = value;
      this.touch(entry);
      return;
    }
    if (this.entries.size === this.capacity) {
      const victim = this.lists[this.fewest].next;
      victim.unlink();
      this.entries.delete(victim.key);
    }
    entry = new CacheEntry(key, value);
    this.entries.set(key, entry);
    entry.insertBefore(this.listOf(1));
    this.fewest = 1;
  }

  private touch(entry: CacheEntry): void {
    entry.unlink();
    const list = this.lists[entry.uses];
    // The entry moves up by exactly one, so no search for the next use count is needed.
    if (this.fewest === entry.uses && list.next === list) this.fewest++;
    entry.uses++;
    entry.insertBefore(this.listOf(entry.uses));
  }

  private listOf(uses: number): CacheEntry {
    return (this.lists[uses] ??= new CacheEntry(-1, -1));
  }
}
