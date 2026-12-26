// Time: O(n)
// Space: O(n)
// Topic: Tree, Depth-First Search
function smallestMissingValueSubtree(parents: number[], nums: number[]): number[] {
  const n = parents.length;
  const answer = new Array<number>(n).fill(1);
  let node = nums.indexOf(1);
  if (node < 0) return answer;

  const firstChild = new Int32Array(n).fill(-1);
  const sibling = new Int32Array(n).fill(-1);
  for (let child = 1; child < n; child++) {
    sibling[child] = firstChild[parents[child]];
    firstChild[parents[child]] = child;
  }
  // Only ancestors of value 1 can miss anything larger, and their subtrees are nested.
  const present = new Uint8Array(100_002);
  const visited = new Uint8Array(n);
  let missing = 1;
  for (; node >= 0; node = parents[node]) {
    const stack = [node];
    visited[node] = 1;
    for (let current = stack.pop(); current !== undefined; current = stack.pop()) {
      present[nums[current]] = 1;
      for (let child = firstChild[current]; child >= 0; child = sibling[child]) {
        if (visited[child]) continue;
        visited[child] = 1;
        stack.push(child);
      }
    }
    while (present[missing]) missing++;
    answer[node] = missing;
  }
  return answer;
}
