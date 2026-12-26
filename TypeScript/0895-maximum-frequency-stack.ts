// Time: O(1) expected per operation
// Space: O(n)
// Topic: Hash Table, Stack, Design
class FreqStack {
  private readonly frequency = new Map<number, number>();
  // layers[f] lists, in push order, the values that reached frequency f + 1.
  private readonly layers: number[][] = [];

  push(val: number): void {
    const count = this.frequency.get(val) ?? 0;
    this.frequency.set(val, count + 1);
    if (count === this.layers.length) this.layers.push([]);
    this.layers[count].push(val);
  }

  pop(): number {
    const layer = this.layers[this.layers.length - 1];
    const val = layer.pop() ?? -1;
    if (layer.length === 0) this.layers.pop();
    this.frequency.set(val, this.layers.length - (layer.length === 0 ? 0 : 1));
    return val;
  }
}
