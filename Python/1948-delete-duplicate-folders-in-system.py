# Time: O(c log c) for total path length c
# Space: O(c)
# Topic: Trie, Hash Table, Serialization
class Solution:
    def deleteDuplicateFolder(self, paths: list[list[str]]) -> list[list[str]]:
        # Parents precede children once sorted by depth.
        children, parent = [{}], [0]
        for path in sorted(paths, key=len):
            node = 0
            for name in path[:-1]:
                node = children[node][name]
            children[node][path[-1]] = len(children)
            parent.append(node)
            children.append({})
        # Equal ids mean identical structure; id 0 is an empty folder.
        ids, shape, count = {(): 0}, [0] * len(children), [0] * (len(children) + 1)
        for node in range(len(children) - 1, 0, -1):
            key = tuple(sorted((name, shape[child]) for name, child in children[node].items()))
            shape[node] = ids.setdefault(key, len(ids))
            count[shape[node]] += 1
        remaining, stack = [], [(0, [])]
        while stack:
            node, path = stack.pop()
            for name, child in children[node].items():
                if shape[child] and count[shape[child]] > 1:
                    continue
                remaining.append(path + [name])
                stack.append((child, remaining[-1]))
        return remaining
