// Time: O(n)
// Space: O(n)
// Topic: Graph, Cycle Detection, Prefix Sum, Depth-First Search
function getMaxFunctionValue(receiver: number[], k: number): number {
  const n = receiver.length;
  // Removing players without senders repeatedly leaves exactly the cycles.
  const senders = new Int32Array(n);
  for (const next of receiver) senders[next]++;
  const outside: number[] = [];
  for (let i = 0; i < n; i++) if (senders[i] === 0) outside.push(i);
  for (const i of outside) if (--senders[receiver[i]] === 0) outside.push(receiver[i]);
  // The removed players form trees that hang on the cycles.
  const firstChild = new Int32Array(n).fill(-1);
  const sibling = new Int32Array(n);
  for (const i of outside) {
    sibling[i] = firstChild[receiver[i]];
    firstChild[receiver[i]] = i;
  }

  let best = 0;
  const path = new Int32Array(n);
  const pathSum = new Float64Array(n);
  const visited = new Uint8Array(n);
  for (let start = 0; start < n; start++) {
    if (senders[start] === 0 || visited[start]) continue;
    const cycle: number[] = [];
    const prefix = [0];
    for (let i = start; !visited[i]; i = receiver[i]) {
      visited[i] = 1;
      cycle.push(i);
      prefix.push(prefix[prefix.length - 1] + i);
    }
    const length = cycle.length;
    // Sum of the next count players from a cycle position on; at most 10^15 and thus exact.
    const around = (from: number, count: number): number => {
      const end = from + (count % length);
      const wrapped = end > length ? prefix[length] + prefix[end - length] : prefix[end];
      return Math.floor(count / length) * prefix[length] + wrapped - prefix[from];
    };

    for (let from = 0; from < length; from++) {
      best = Math.max(best, around(from, k + 1));
      // path[1..depth] leads from the tree below the cycle position to the current player.
      let depth = 0;
      let node = firstChild[cycle[from]];
      while (node >= 0 || depth > 0) {
        if (node < 0) {
          node = sibling[path[depth--]];
          continue;
        }
        path[++depth] = node;
        pathSum[depth] = pathSum[depth - 1] + node;
        const score = k < depth ? pathSum[depth] - pathSum[depth - k - 1] : pathSum[depth] + around(from, k + 1 - depth);
        best = Math.max(best, score);
        node = firstChild[node];
      }
    }
  }
  return best;
}
