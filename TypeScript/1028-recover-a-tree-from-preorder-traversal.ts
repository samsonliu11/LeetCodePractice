// Time: O(n)
// Space: O(h) excluding the output
// Topic: Tree, Stack, Parsing
function recoverFromPreorder(traversal: string): TreeNode | null {
  // path[d] is the latest node at depth d on the way to the current node.
  const path: TreeNode[] = [];
  let i = 0;
  while (i < traversal.length) {
    let depth = 0;
    while (traversal[i] === "-") {
      depth++;
      i++;
    }
    let value = 0;
    while (i < traversal.length && traversal[i] !== "-") value = value * 10 + Number(traversal[i++]);
    const node = new TreeNode(value);
    path.length = depth;
    if (depth > 0) {
      const parent = path[depth - 1];
      if (parent.left) parent.right = node;
      else parent.left = node;
    }
    path.push(node);
  }
  return path[0];
}
