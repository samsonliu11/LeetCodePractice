// Time: O(n)
// Space: O(n)
// Topic: Tree, Queue, Serialization
function serialize(root: TreeNode | null): string {
  const tokens: string[] = [];
  const queue: (TreeNode | null)[] = [root];
  for (let head = 0; head < queue.length; head++) {
    const node = queue[head];
    tokens.push(node ? String(node.val) : "");
    if (node) queue.push(node.left, node.right);
  }
  return tokens.join(",");
}

function deserialize(data: string): TreeNode | null {
  const nodes = data.split(",").map((token) => (token ? new TreeNode(Number(token)) : null));
  // Children follow in level order, two per existing node.
  let child = 1;
  for (const node of nodes) {
    if (!node) continue;
    node.left = nodes[child++];
    node.right = nodes[child++];
  }
  return nodes[0];
}
