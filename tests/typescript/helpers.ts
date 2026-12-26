// Shared helpers for TypeScript solution tests.
import assert from "node:assert/strict";
import { isDeepStrictEqual } from "node:util";

const SEED = 20261226;

Object.assign(globalThis, {
  ListNode: class {
    constructor(public val = 0, public next: ListNode | null = null) {}
  },
  TreeNode: class {
    constructor(public val = 0, public left: TreeNode | null = null, public right: TreeNode | null = null) {}
  },
});

export function equal(actual: unknown, expected: unknown, context?: unknown): void {
  if (isDeepStrictEqual(actual, expected)) return;
  if (context !== undefined) console.error("input:", JSON.stringify(context)?.slice(0, 2000));
  // A full diff of long arrays takes minutes, so report only the first difference.
  if (Array.isArray(actual) && Array.isArray(expected) && Math.max(actual.length, expected.length) > 200) {
    assert.equal(actual.length, expected.length, "different lengths");
    const at = actual.findIndex((item, i) => !isDeepStrictEqual(item, expected[i]));
    assert.deepEqual(actual[at], expected[at], `different items at index ${at}`);
  }
  assert.deepEqual(actual, expected);
}

export function ok(condition: boolean, context?: unknown): asserts condition {
  if (!condition) assert.fail(JSON.stringify(context)?.slice(0, 2000) ?? "condition does not hold");
}

export function close(actual: number | number[], expected: number | number[], tolerance = 1e-5, context?: unknown): void {
  const [values, targets] = [[actual].flat(), [expected].flat()];
  equal(values.length, targets.length, context);
  values.forEach((value, i) => ok(Math.abs(value - targets[i]) <= tolerance, { value, target: targets[i], index: i, context }));
}

export function sorted<T>(items: Iterable<T>): T[] {
  const key = (item: T): string => JSON.stringify(item);
  return [...items].sort((a, b) =>
    typeof a === "number" && typeof b === "number" ? a - b : key(a) < key(b) ? -1 : key(a) > key(b) ? 1 : 0,
  );
}

// Process CPU time, so parallel validation jobs do not inflate the measurement.
export function within<T>(milliseconds: number, run: () => T): T {
  const start = process.cpuUsage();
  const value = run();
  const { user, system } = process.cpuUsage(start);
  const elapsed = (user + system) / 1000;
  ok(elapsed < milliseconds, `took ${elapsed.toFixed(0)} ms of CPU time, budget ${milliseconds} ms`);
  return value;
}

export class Random {
  private state: number;

  constructor(offset = 0) {
    this.state = (SEED + offset) | 0;
  }

  next(): number {
    this.state = (this.state + 0x6d2b79f5) | 0;
    let t = Math.imul(this.state ^ (this.state >>> 15), 1 | this.state);
    t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
    return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
  }

  int(low: number, high: number): number {
    return low + Math.floor(this.next() * (high - low + 1));
  }

  bool(probability = 0.5): boolean {
    return this.next() < probability;
  }

  pick<T>(items: ArrayLike<T>): T {
    return items[this.int(0, items.length - 1)];
  }

  ints(length: number, low: number, high: number): number[] {
    return Array.from({ length }, () => this.int(low, high));
  }

  string(alphabet: string, length: number): string {
    return Array.from({ length }, () => this.pick(alphabet)).join("");
  }

  shuffle<T>(items: T[]): T[] {
    for (let i = items.length - 1; i > 0; i--) {
      const j = this.int(0, i);
      [items[i], items[j]] = [items[j], items[i]];
    }
    return items;
  }

  // Edges of a random labelled tree; `spread` limits how far back a parent may be (1 gives a path).
  tree(n: number, spread = n): [number, number][] {
    const label = this.shuffle(Array.from({ length: n }, (_, i) => i));
    return this.shuffle(
      Array.from({ length: n - 1 }, (_, i): [number, number] => {
        const edge: [number, number] = [label[i + 1], label[this.int(Math.max(0, i + 1 - spread), i)]];
        return this.bool() ? edge : [edge[1], edge[0]];
      }),
    );
  }

  // Parent array of a random tree rooted at 0, with the same meaning of `spread`.
  parents(n: number, spread = n): number[] {
    const label = [0, ...this.shuffle(range(n - 1, 1))];
    const parent = new Array<number>(n).fill(-1);
    for (let i = 1; i < n; i++) parent[label[i]] = label[this.int(Math.max(0, i - spread), i - 1)];
    return parent;
  }

  binaryTree(n: number, value: () => number): TreeNode | null {
    if (n === 0) return null;
    const left = this.int(0, n - 1);
    return new TreeNode(value(), this.binaryTree(left, value), this.binaryTree(n - 1 - left, value));
  }
}

export function range(length: number, start = 0): number[] {
  return Array.from({ length }, (_, i) => start + i);
}

export function* permutations<T>(items: T[]): Generator<T[]> {
  if (items.length === 0) yield [];
  for (let i = 0; i < items.length; i++) {
    for (const rest of permutations([...items.slice(0, i), ...items.slice(i + 1)])) yield [items[i], ...rest];
  }
}

// Every tuple of `length` items drawn with repetition.
export function* tuples<T>(items: readonly T[], length: number): Generator<T[]> {
  if (length === 0) yield [];
  else for (const rest of tuples(items, length - 1)) for (const item of items) yield [...rest, item];
}

export function list(values: number[]): ListNode | null {
  return values.reduceRight<ListNode | null>((next, value) => new ListNode(value, next), null);
}

export function listValues(node: ListNode | null): number[] {
  const values: number[] = [];
  for (; node; node = node.next) values.push(node.val);
  return values;
}

// LeetCode's level-order encoding, in which the children of missing nodes are omitted.
export function tree(values: (number | null)[]): TreeNode | null {
  if (values.length === 0 || values[0] === null) return null;
  const root = new TreeNode(values[0]);
  const queue = [root];
  for (let i = 1, head = 0; i < values.length; head++) {
    const [left, right] = [values[i++] ?? null, values[i++] ?? null];
    if (left !== null) queue.push((queue[head].left = new TreeNode(left)));
    if (right !== null) queue.push((queue[head].right = new TreeNode(right)));
  }
  return root;
}

export function treeValues(root: TreeNode | null): (number | null)[] {
  const values: (number | null)[] = [];
  const queue = [root];
  for (let head = 0; head < queue.length; head++) {
    const node = queue[head];
    values.push(node ? node.val : null);
    if (node) queue.push(node.left, node.right);
  }
  while (values.length && values[values.length - 1] === null) values.pop();
  return values;
}
