// Time: O(L log L) for total path length L
// Space: O(L)
// Topic: Hash Table, Trie, Serialization
function deleteDuplicateFolder(paths: string[][]): string[][] {
  // Folder 0 is the root; a folder is always created after its parent.
  const children: Map<string, number>[] = [new Map()];
  const nodes = paths.map((path) => {
    let node = 0;
    for (const name of path) {
      let child = children[node].get(name);
      if (child === undefined) {
        child = children.length;
        children.push(new Map());
        children[node].set(name, child);
      }
      node = child;
    }
    return node;
  });

  // Equal shapes share an identifier, so each key only names the direct children.
  const shapes = new Map<string, number>();
  const shape = new Array<number>(children.length).fill(0);
  const copies: number[] = [0];
  for (let node = children.length - 1; node > 0; node--) {
    if (children[node].size === 0) continue;
    const key = [...children[node]].map(([name, child]) => `${name}:${shape[child]}`).sort().join();
    let id = shapes.get(key);
    if (id === undefined) {
      id = copies.length;
      shapes.set(key, id);
      copies.push(0);
    }
    shape[node] = id;
    copies[id]++;
  }

  const removed = new Array<boolean>(children.length).fill(false);
  for (let node = 0; node < children.length; node++) {
    removed[node] ||= copies[shape[node]] > 1;
    if (removed[node]) for (const child of children[node].values()) removed[child] = true;
  }
  return paths.filter((_, i) => !removed[nodes[i]]);
}
