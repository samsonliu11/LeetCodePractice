// Time: O(n)
// Space: O(n)
// Topic: Dynamic Programming, Tree, Binary Search Tree
function maxSumBST(root: TreeNode | null): number {
  const nodes: TreeNode[] = root ? [root] : [];
  const parent = [-1];
  for (let i = 0; i < nodes.length; i++) {
    for (const child of [nodes[i].left, nodes[i].right]) {
      if (!child) continue;
      nodes.push(child);
      parent.push(i);
    }
  }
  const low = nodes.map((node) => node.val);
  const high = nodes.map((node) => node.val);
  const sum = nodes.map((node) => node.val);
  const valid = new Array<boolean>(nodes.length).fill(true);
  let best = 0;
  // Children come after their parent, so each node is complete when it is reached backwards.
  for (let i = nodes.length - 1; i >= 0; i--) {
    if (valid[i]) best = Math.max(best, sum[i]);
    if (i === 0) break;
    const p = parent[i];
    const value = nodes[p].val;
    if (nodes[p].left === nodes[i]) {
      valid[p] &&= valid[i] && high[i] < value;
      low[p] = low[i];
    } else {
      valid[p] &&= valid[i] && low[i] > value;
      high[p] = high[i];
    }
    sum[p] += sum[i];
  }
  return best;
}
