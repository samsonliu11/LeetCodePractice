# Time: O(n + c) for n = |target| and total word length c
# Space: O(n + c)
# Topic: Greedy, String Matching, Trie
class Solution:
    def minValidStrings(self, words: list[str], target: str) -> int:
        # One dict per trie node; every node is a valid string.
        child, depth = [{}], [0]
        for word in words:
            node = 0
            for c in word:
                following = child[node].get(c)
                if following is None:
                    following = child[node][c] = len(child)
                    child.append({})
                    depth.append(depth[node] + 1)
                node = following
        fail, order = [0] * len(child), [0]
        for node in order:
            for c, following in child[node].items():
                order.append(following)
                if node:
                    link = fail[node]
                    while link and c not in child[link]:
                        link = fail[link]
                    fail[following] = child[link].get(c, 0)
        # best never decreases, so the longest valid string ending here is the right one.
        best, node = [0], 0
        for c in target:
            while node and c not in child[node]:
                node = fail[node]
            node = child[node].get(c, 0)
            if not node:
                return -1
            best.append(best[-depth[node]] + 1)
        return best[-1]
