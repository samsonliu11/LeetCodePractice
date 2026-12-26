// Time: O(k^n)
// Space: O(k^n)
// Topic: Graph, Eulerian Path
function crackSafe(n: number, k: number): string {
  // Nodes are the last n - 1 digits and every edge is one password.
  const nodes = k ** (n - 1);
  const used = new Uint8Array(nodes);
  const path = [0];
  const digits: number[] = [];
  while (path.length > 0) {
    const node = path[path.length - 1];
    if (used[node] < k) {
      path.push((node * k + used[node]++) % nodes);
    } else {
      path.pop();
      // The digit that led into a finished node is its last one.
      if (path.length > 0) digits.push(used[node] && nodes > 1 ? node % k : digits.length);
    }
  }
  return "0".repeat(n - 1) + digits.reverse().join("");
}
