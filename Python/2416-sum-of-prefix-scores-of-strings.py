# Time: O(c) for total word length c
# Space: O(c)
# Topic: Trie, Hash Table, Counting
class Solution:
    def sumPrefixScores(self, words: list[str]) -> list[int]:
        # child maps (node, letter) packed into one integer to the next node.
        child, count, paths = {}, [0], []
        for word in words:
            node, path = 0, []
            for c in word.encode():
                key = node << 7 | c
                node = child.get(key)
                if node is None:
                    node = child[key] = len(count)
                    count.append(0)
                count[node] += 1
                path.append(node)
            paths.append(path)
        return [sum(count[node] for node in path) for path in paths]
