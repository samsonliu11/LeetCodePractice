# Time: O(c) for total word length c
# Space: O(c)
# Topic: Trie, Counting, String
class Solution:
    def longestCommonPrefix(self, words: list[str], k: int) -> list[int]:
        n = len(words)
        if n <= k:
            return [0] * n
        child, count, depth = {}, [0], [0]
        ends = []
        for word in words:
            node = 0
            for c in word.encode():
                key = node << 7 | c
                following = child.get(key)
                if following is None:
                    following = child[key] = len(count)
                    count.append(0)
                    depth.append(depth[node] + 1)
                node = following
                count[node] += 1
            ends.append(node)
        # Nodes shared by more than k words survive any removal; exactly k only if off the path.
        safe = max((d for c, d in zip(count, depth) if c > k), default=0)
        exact = [0] * (max(depth) + 1)
        for c, d in zip(count, depth):
            exact[d] += c == k
        deep = [d for d in range(len(exact) - 1, safe, -1) if exact[d]]
        parent = [0] * len(count)
        for key, node in child.items():
            parent[node] = key >> 7
        answer = []
        for node in ends:
            path = set()
            while node:
                if count[node] == k:
                    path.add(depth[node])
                node = parent[node]
            answer.append(next((d for d in deep if exact[d] > (d in path)), safe))
        return answer
