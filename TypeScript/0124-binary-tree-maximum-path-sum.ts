// Time: O(n)
// Space: O(n)
// Topic: Dynamic Programming, Tree
function maxPathSum(root: TreeNode | null): number {
  // Level order instead of recursion: a chain of 30000 nodes would exhaust the call stack.
  const nodes: TreeNode[] = root ? [root] : [];
  const parent = [-1];
  for (let i = 0; i < nodes.length; i++) {
    for (const child of [nodes[i].left, nodes[i].right]) {
      if (!child) continue;
      nodes.push(child);
      parent.push(i);
    }
  }
  // arm[i] is the best nonnegative downward sum among the children of i seen so far.
  const arm = new Array<number>(nodes.length).fill(0);
  let best = -Infinity;
  for (let i = nodes.length - 1; i >= 0; i--) {
    const gain = nodes[i].val + arm[i];
    best = Math.max(best, gain);
    if (i === 0) break;
    const p = parent[i];
    best = Math.max(best, nodes[p].val + arm[p] + gain);
    arm[p] = Math.max(arm[p], gain);
  }
  return best;
}
