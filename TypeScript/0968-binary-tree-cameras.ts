// Time: O(n)
// Space: O(n)
// Topic: Greedy, Tree, Breadth-First Search
function minCameraCover(root: TreeNode | null): number {
  const nodes: TreeNode[] = root ? [root] : [];
  const parent = [0];
  for (let i = 0; i < nodes.length; i++) {
    for (const child of [nodes[i].left, nodes[i].right]) {
      if (!child) continue;
      nodes.push(child);
      parent.push(i);
    }
  }
  const camera = new Uint8Array(nodes.length);
  const covered = new Uint8Array(nodes.length);
  let cameras = 0;
  for (let i = nodes.length - 1; i >= 0; i--) {
    const p = parent[i];
    if (covered[i] || camera[p]) continue;
    // Everything deeper is covered, so the parent is the most useful place to watch node i from.
    camera[p] = 1;
    covered[p] = covered[parent[p]] = 1;
    cameras++;
  }
  return cameras;
}
