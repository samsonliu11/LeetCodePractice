// Time: O(n + m + E)
// Space: O(n + m + E)
// Topic: Graph, Topological Sort
function sortItems(n: number, m: number, group: number[], beforeItems: number[][]): number[] {
  // Items without a group get one of their own.
  let groups = m;
  const groupOf = group.map((id) => (id < 0 ? groups++ : id));

  const itemNext: number[][] = Array.from({ length: n }, () => []);
  const groupNext: number[][] = Array.from({ length: groups }, () => []);
  beforeItems.forEach((before, item) => {
    for (const earlier of before) {
      if (groupOf[earlier] === groupOf[item]) itemNext[earlier].push(item);
      else groupNext[groupOf[earlier]].push(groupOf[item]);
    }
  });

  const topological = (next: number[][]): number[] => {
    const incoming = new Int32Array(next.length);
    for (const targets of next) for (const target of targets) incoming[target]++;
    const order: number[] = [];
    for (let v = 0; v < next.length; v++) if (incoming[v] === 0) order.push(v);
    for (let head = 0; head < order.length; head++) {
      for (const target of next[order[head]]) if (--incoming[target] === 0) order.push(target);
    }
    return order;
  };

  const itemOrder = topological(itemNext);
  const groupOrder = topological(groupNext);
  if (itemOrder.length < n || groupOrder.length < groups) return [];
  const members: number[][] = Array.from({ length: groups }, () => []);
  for (const item of itemOrder) members[groupOf[item]].push(item);
  return groupOrder.flatMap((id) => members[id]);
}
