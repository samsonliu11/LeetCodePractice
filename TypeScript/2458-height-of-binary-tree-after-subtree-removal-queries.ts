// Time: O(n + q)
// Space: O(n)
// Topic: Tree, Breadth-First Search
function treeQueries(root: TreeNode | null, queries: number[]): number[] {
  const nodes: TreeNode[] = root ? [root] : [];
  const parent = [-1];
  const depth = [0];
  for (let i = 0; i < nodes.length; i++) {
    for (const child of [nodes[i].left, nodes[i].right]) {
      if (!child) continue;
      nodes.push(child);
      parent.push(i);
      depth.push(depth[i] + 1);
    }
  }
  // lowest[i] is the depth of the deepest node in the subtree of i.
  const lowest = [...depth];
  for (let i = nodes.length - 1; i > 0; i--) lowest[parent[i]] = Math.max(lowest[parent[i]], lowest[i]);

  // Without a subtree, the height comes from the best other node on its level or ends one level above.
  const height = new Array<number>(nodes.length + 1).fill(0);
  for (let start = 0; start < nodes.length; ) {
    let end = start;
    let best = start;
    let second = depth[start] - 1;
    while (++end < nodes.length && depth[end] === depth[start]) {
      if (lowest[end] > lowest[best]) {
        second = lowest[best];
        best = end;
      } else {
        second = Math.max(second, lowest[end]);
      }
    }
    for (let i = start; i < end; i++) height[nodes[i].val] = i === best ? second : lowest[best];
    start = end;
  }
  return queries.map((value) => height[value]);
}
