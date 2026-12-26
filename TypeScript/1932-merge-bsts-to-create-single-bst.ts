// Time: O(n)
// Space: O(n)
// Topic: Hash Table, Tree, Binary Search Tree
function canMerge(trees: Array<TreeNode | null>): TreeNode | null {
  const pending = new Map<number, TreeNode>();
  const leaves = new Set<number>();
  for (const tree of trees) {
    if (!tree) continue;
    pending.set(tree.val, tree);
    if (tree.left) leaves.add(tree.left.val);
    if (tree.right) leaves.add(tree.right.val);
  }
  // The final root is the only one that no leaf can absorb.
  const root = [...pending.values()].find((tree) => !leaves.has(tree.val));
  if (!root) return null;
  pending.delete(root.val);

  // An in-order walk grafts trees onto leaves on arrival and checks the ordering.
  const stack: TreeNode[] = [];
  let previous = -Infinity;
  let current: TreeNode | null = root;
  while (current || stack.length > 0) {
    while (current) {
      const graft: TreeNode | undefined = current.left || current.right ? undefined : pending.get(current.val);
      if (graft) {
        pending.delete(graft.val);
        current.left = graft.left;
        current.right = graft.right;
      }
      stack.push(current);
      current = current.left;
    }
    const node = stack.pop();
    if (!node || node.val <= previous) return null;
    previous = node.val;
    current = node.right;
  }
  return pending.size === 0 ? root : null;
}
